#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <getopt.h>
#include <ctype.h>

/* Simple string buffer */
typedef struct {
    char *data;
    size_t size;
    size_t capacity;
} Buffer;

void buffer_init(Buffer *b) {
    b->data = malloc(1024);
    b->data[0] = '\0';
    b->size = 0;
    b->capacity = 1024;
}

void buffer_append(Buffer *b, const char *s) {
    size_t len = strlen(s);
    if (b->size + len + 1 > b->capacity) {
        b->capacity = (b->size + len + 1) * 2;
        b->data = realloc(b->data, b->capacity);
    }
    memcpy(b->data + b->size, s, len);
    b->size += len;
    b->data[b->size] = '\0';
}

void buffer_free(Buffer *b) {
    free(b->data);
}

/* JSON generation helpers */
void json_escape(Buffer *b, const char *s) {
    while (*s) {
        switch (*s) {
            case '"':  buffer_append(b, "\\\""); break;
            case '\\': buffer_append(b, "\\\\"); break;
            case '\b': buffer_append(b, "\\b");  break;
            case '\f': buffer_append(b, "\\f");  break;
            case '\n': buffer_append(b, "\\n");  break;
            case '\r': buffer_append(b, "\\r");  break;
            case '\t': buffer_append(b, "\\t");  break;
            default:
                if ((unsigned char)*s < 32) {
                    char buf[8];
                    sprintf(buf, "\\u%04x", (unsigned char)*s);
                    buffer_append(b, buf);
                } else {
                    char buf[2] = {*s, '\0'};
                    buffer_append(b, buf);
                }
        }
        s++;
    }
}

/* Data structures to store extracted information */
typedef struct {
    char *name;
    char *description;
    char **notes;
    int notes_count;
} KeyboardFunctionComments;

typedef struct {
    char *func_name;
    KeyboardFunctionComments comments;
} KeyboardFunction;

typedef struct {
    KeyboardFunction *functions;
    int count;
} KeyboardFunctionsList;

typedef struct {
    char **physical_positions;
    int physical_count;
    char **matrix_positions;
    int matrix_count;
} Mappings;

Mappings mappings;
KeyboardFunctionsList kf_list;

/* Utility to trim strings */
char *trim(char *s) {
    while (isspace((unsigned char)*s)) s++;
    if (*s == 0) return s;
    char *end = s + strlen(s) - 1;
    while (end > s && isspace((unsigned char)*end)) end--;
    end[1] = '\0';
    return s;
}

/* Parsing kbfun_ functions and comments */
void parse_comments(const char *comments_str, KeyboardFunctionComments *res) {
    res->name = NULL;
    res->description = NULL;
    res->notes = NULL;
    res->notes_count = 0;

    char *copy = strdup(comments_str);
    char *line = strtok(copy, "\n");
    char *current_field = NULL;
    Buffer current_val;
    buffer_init(&current_val);

    while (line) {
        char *tline = trim(line);
        if (tline[0] == '[' && tline[strlen(tline)-1] == ']') {
            if (current_field) {
                char *val = trim(current_val.data);
                if (strcmp(current_field, "name") == 0) {
                    res->name = strdup(val);
                } else if (strcmp(current_field, "description") == 0) {
                    res->description = strdup(val);
                } else if (strcmp(current_field, "note") == 0) {
                    res->notes = realloc(res->notes, sizeof(char*) * (res->notes_count + 1));
                    res->notes[res->notes_count++] = strdup(val);
                } else {
                    res->notes = realloc(res->notes, sizeof(char*) * (res->notes_count + 1));
                    res->notes[res->notes_count++] = strdup(val);
                }
            }
            current_field = strdup(tline + 1);
            current_field[strlen(current_field)-1] = '\0';
            current_val.data[0] = '\0';
            current_val.size = 0;
        } else {
            if (current_val.size > 0 && current_val.data[current_val.size-1] == '.') {
                buffer_append(&current_val, " ");
            }
            buffer_append(&current_val, " ");
            buffer_append(&current_val, tline);
        }
        line = strtok(NULL, "\n");
    }
    if (current_field) {
        char *val = trim(current_val.data);
        if (strcmp(current_field, "name") == 0) {
            res->name = strdup(val);
        } else if (strcmp(current_field, "description") == 0) {
            res->description = strdup(val);
        } else if (strcmp(current_field, "note") == 0) {
            res->notes = realloc(res->notes, sizeof(char*) * (res->notes_count + 1));
            res->notes[res->notes_count++] = strdup(val);
        } else {
            res->notes = realloc(res->notes, sizeof(char*) * (res->notes_count + 1));
            res->notes[res->notes_count++] = strdup(val);
        }
    }
    buffer_free(&current_val);
    free(copy);
}

void find_keyboard_functions(const char *path) {
    DIR *dir = opendir(path);
    if (!dir) return;
    struct dirent *entry;
    while ((entry = readdir(dir))) {
        if (entry->d_name[0] == '.') continue;
        char full_path[1024];
        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);
        struct stat st;
        stat(full_path, &st);
        if (S_ISDIR(st.st_mode)) {
            find_keyboard_functions(full_path);
        } else if (strstr(entry->d_name, ".c")) {
            FILE *f = fopen(full_path, "r");
            if (!f) continue;
            char line[2048];
            Buffer comments_buf;
            buffer_init(&comments_buf);
            int in_comments = 0;
            while (fgets(line, sizeof(line), f)) {
                char *tline = trim(line);
                if (strcmp(tline, "/*") == 0) {
                    in_comments = 1;
                    comments_buf.data[0] = '\0';
                    comments_buf.size = 0;
                } else if (strcmp(tline, "*/") == 0) {
                    in_comments = 0;
                } else if (in_comments) {
                    if (tline[0] == '*') tline++;
                    buffer_append(&comments_buf, trim(tline));
                    buffer_append(&comments_buf, "\n");
                } else {
                    char func_name[256];
                    if (sscanf(line, "void kbfun_%255[^( ]", func_name) == 1) {
                        char full_func_name[300];
                        snprintf(full_func_name, sizeof(full_func_name), "kbfun_%s", func_name);
                        kf_list.functions = realloc(kf_list.functions, sizeof(KeyboardFunction) * (kf_list.count + 1));
                        kf_list.functions[kf_list.count].func_name = strdup(full_func_name);
                        parse_comments(comments_buf.data, &kf_list.functions[kf_list.count].comments);
                        kf_list.count++;
                        comments_buf.data[0] = '\0';
                        comments_buf.size = 0;
                    }
                }
            }
            buffer_free(&comments_buf);
            fclose(f);
        }
    }
    closedir(dir);
}

void parse_matrix_file(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return;
    Buffer b;
    buffer_init(&b);
    char line[2048];
    while (fgets(line, sizeof(line), f)) buffer_append(&b, line);
    fclose(f);

    char *macro_start = strstr(b.data, "#define KB_MATRIX_LAYER");
    if (!macro_start) { buffer_free(&b); return; }

    char *params_start = strchr(macro_start, '(');
    char *params_end = strchr(params_start, ')');
    
    char *params = strndup(params_start + 1, params_end - params_start - 1);
    char *p = strtok(params, ", \t\n\r");
    while (p) {
        if (strncmp(p, "k", 1) == 0 && strlen(p) == 3) {
            mappings.physical_positions = realloc(mappings.physical_positions, sizeof(char*) * (mappings.physical_count + 1));
            mappings.physical_positions[mappings.physical_count++] = strdup(p);
        }
        p = strtok(NULL, ", \t\n\r");
    }
    free(params);

    char *matrix_start = strchr(params_end, '{');
    char *matrix_end = strrchr(matrix_start, '}');
    char *matrix_text = strndup(matrix_start, matrix_end - matrix_start + 1);
    
    char *m = strtok(matrix_text, ", \t\n\r{}");
    while (m) {
        if ((strncmp(m, "k", 1) == 0 && strlen(m) == 3) || strcmp(m, "na") == 0) {
            mappings.matrix_positions = realloc(mappings.matrix_positions, sizeof(char*) * (mappings.matrix_count + 1));
            mappings.matrix_positions[mappings.matrix_count++] = strdup(m);
        }
        m = strtok(NULL, ", \t\n\r{}");
    }
    free(matrix_text);
    buffer_free(&b);
}

/* Layout parsing requires gcc -E */
typedef struct {
    long code;
    char *press;
    char *release;
} KeyMapping;

typedef struct {
    KeyMapping *keys;
    int key_count;
} Layer;

typedef struct {
    Layer *layers;
    int layer_count;
} Layout;

Layout layout_data;

void extract_matrix(Buffer *b, const char *name, char ***out_layers, int *out_layer_count) {
    char search[256];
    snprintf(search, sizeof(search), "%s", name);
    char *start = strstr(b->data, search);
    if (!start) return;
    start = strchr(start, '=');
    if (!start) return;
    start = strchr(start, '{'); // outer {
    if (!start) return;

    int depth = 0;
    char *p = start;
    int layer_idx = -1;
    Buffer current_layer_buf;
    buffer_init(&current_layer_buf);

    while (*p) {
        if (*p == '{') {
            depth++;
            if (depth == 2) {
                layer_idx++;
                current_layer_buf.data[0] = '\0';
                current_layer_buf.size = 0;
            }
        } else if (*p == '}') {
            if (depth == 2) {
                *out_layers = realloc(*out_layers, sizeof(char*) * (layer_idx + 1));
                (*out_layers)[layer_idx] = strdup(current_layer_buf.data);
                *out_layer_count = layer_idx + 1;
            }
            depth--;
            if (depth == 0) break;
        } else if (depth >= 2) {
            char buf[2] = {*p, '\0'};
            buffer_append(&current_layer_buf, buf);
        }
        p++;
    }
    buffer_free(&current_layer_buf);
}

void parse_layout_file(const char *path) {
    char cmd[1024];
    /* Use -D__AVR_ATmega32U4__ and other flags to satisfy headers if needed, 
       but here we just want to avoid the fatal error of missing avr headers.
       We can add a fake include path or just ignore missing headers. */
    snprintf(cmd, sizeof(cmd), "gcc -DPROGMEM= -D'pgm_read_word(x)=(*(x))' -E %s 2>/dev/null", path);
    FILE *pp = popen(cmd, "r");
    if (!pp) return;

    Buffer b;
    buffer_init(&b);
    char line[4096];
    while (fgets(line, sizeof(line), pp)) buffer_append(&b, line);
    pclose(pp);

    char **code_layers = NULL, **press_layers = NULL, **release_layers = NULL;
    int code_layer_count = 0, press_layer_count = 0, release_layer_count = 0;

    extract_matrix(&b, "_kb_layout", &code_layers, &code_layer_count);
    extract_matrix(&b, "_kb_layout_press", &press_layers, &press_layer_count);
    extract_matrix(&b, "_kb_layout_release", &release_layers, &release_layer_count);

    if (code_layer_count > 0) {
        layout_data.layers = malloc(sizeof(Layer) * code_layer_count);
        layout_data.layer_count = code_layer_count;
        for (int i = 0; i < code_layer_count; i++) {
            layout_data.layers[i].keys = NULL;
            layout_data.layers[i].key_count = 0;

            char *c = strtok(code_layers[i], ",");
            while (c) {
                layout_data.layers[i].keys = realloc(layout_data.layers[i].keys, sizeof(KeyMapping) * (layout_data.layers[i].key_count + 1));
                char *tc = trim(c);
                if (strncmp(tc, "0x", 2) == 0 || strncmp(tc, "0X", 2) == 0) {
                    layout_data.layers[i].keys[layout_data.layers[i].key_count].code = strtol(tc, NULL, 16);
                } else {
                    layout_data.layers[i].keys[layout_data.layers[i].key_count].code = strtol(tc, NULL, 10);
                }
                layout_data.layers[i].key_count++;
                c = strtok(NULL, ",");
            }

            int k = 0;
            char *pr = strtok(press_layers[i], ",");
            while (pr && k < layout_data.layers[i].key_count) {
                char *tpr = trim(pr);
                if (tpr[0] == '&') tpr++;
                if (strcmp(tpr, "((void *)0)") == 0 || strcmp(tpr, "0") == 0) tpr = "NULL";
                layout_data.layers[i].keys[k].press = strdup(tpr);
                k++;
                pr = strtok(NULL, ",");
            }

            k = 0;
            char *re = strtok(release_layers[i], ",");
            while (re && k < layout_data.layers[i].key_count) {
                char *tre = trim(re);
                if (tre[0] == '&') tre++;
                if (strcmp(tre, "((void *)0)") == 0 || strcmp(tre, "0") == 0) tre = "NULL";
                layout_data.layers[i].keys[k].release = strdup(tre);
                k++;
                re = strtok(NULL, ",");
            }
        }
    }

    for(int i=0; i<code_layer_count; i++) free(code_layers[i]); free(code_layers);
    for(int i=0; i<press_layer_count; i++) free(press_layers[i]); free(press_layers);
    for(int i=0; i<release_layer_count; i++) free(release_layers[i]); free(release_layers);
    buffer_free(&b);
}

int main(int argc, char **argv) {
    char *current_date = "", *git_commit_date = "", *git_commit_id = "";
    char *map_file_path = "", *source_code_path = "", *matrix_file_path = "", *layout_file_path = "";

    static struct option long_options[] = {
        {"current-date", required_argument, 0, 'a'},
        {"git-commit-date", required_argument, 0, 'b'},
        {"git-commit-id", required_argument, 0, 'c'},
        {"map-file-path", required_argument, 0, 'd'},
        {"source-code-path", required_argument, 0, 'e'},
        {"matrix-file-path", required_argument, 0, 'f'},
        {"layout-file-path", required_argument, 0, 'g'},
        {0, 0, 0, 0}
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "", long_options, NULL)) != -1) {
        switch (opt) {
            case 'a': current_date = optarg; break;
            case 'b': git_commit_date = optarg; break;
            case 'c': git_commit_id = optarg; break;
            case 'd': map_file_path = optarg; break;
            case 'e': source_code_path = optarg; break;
            case 'f': matrix_file_path = optarg; break;
            case 'g': layout_file_path = optarg; break;
        }
    }

    find_keyboard_functions(source_code_path);
    parse_matrix_file(matrix_file_path);
    parse_layout_file(layout_file_path);

    /* Output JSON */
    printf("{\n");
    printf("    \".meta-data\": {\n");
    printf("        \"version\": 0,\n");
    printf("        \"date-generated\": \"%s\",\n", current_date);
    printf("        \"description\": \"Generated by C version of gen-ui-info\"\n");
    printf("    },\n");
    
    printf("    \"keyboard-functions\": {\n");
    for (int i = 0; i < kf_list.count; i++) {
        printf("        \"%s\": {\n", kf_list.functions[i].func_name);
        printf("            \"comments\": {\n");
        if (kf_list.functions[i].comments.name) {
            printf("                \"name\": \"%s\",\n", kf_list.functions[i].comments.name);
        }
        if (kf_list.functions[i].comments.description) {
            Buffer eb; buffer_init(&eb); json_escape(&eb, kf_list.functions[i].comments.description);
            printf("                \"description\": \"%s\",\n", eb.data);
            buffer_free(&eb);
        }
        printf("                \"notes\": [\n");
        for (int j = 0; j < kf_list.functions[i].comments.notes_count; j++) {
            Buffer eb; buffer_init(&eb); json_escape(&eb, kf_list.functions[i].comments.notes[j]);
            printf("                    \"%s\"%s\n", eb.data, j < kf_list.functions[i].comments.notes_count - 1 ? "," : "");
            buffer_free(&eb);
        }
        printf("                ]\n");
        printf("            }\n");
        printf("        }%s\n", i < kf_list.count - 1 ? "," : "");
    }
    printf("    },\n");

    printf("    \"mappings\": {\n");
    printf("        \"physical-positions\": [\n");
    for (int i = 0; i < mappings.physical_count; i++) {
        printf("            \"%s\"%s\n", mappings.physical_positions[i], i < mappings.physical_count - 1 ? "," : "");
    }
    printf("        ],\n");
    printf("        \"matrix-positions\": [\n");
    for (int i = 0; i < mappings.matrix_count; i++) {
        printf("            \"%s\"%s\n", mappings.matrix_positions[i], i < mappings.matrix_count - 1 ? "," : "");
    }
    printf("        ],\n");
    printf("        \"matrix-layout\": [\n");
    for (int i = 0; i < layout_data.layer_count; i++) {
        printf("            [\n");
        for (int j = 0; j < layout_data.layers[i].key_count; j++) {
            printf("                [%ld, \"%s\", \"%s\"]%s\n", 
                layout_data.layers[i].keys[j].code,
                layout_data.layers[i].keys[j].press,
                layout_data.layers[i].keys[j].release,
                j < layout_data.layers[i].key_count - 1 ? "," : "");
        }
        printf("            ]%s\n", i < layout_data.layer_count - 1 ? "," : "");
    }
    printf("        ]\n");
    printf("    },\n");

    printf("    \"miscellaneous\": {\n");
    printf("        \"git-commit-date\": \"%s\",\n", git_commit_date);
    printf("        \"git-commit-id\": \"%s\"\n", git_commit_id);
    printf("    }\n");
    printf("}\n");

    return 0;
}
