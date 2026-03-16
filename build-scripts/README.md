# Build Scripts

This directory contains build scripts for generating firmware metadata and layout visualizations.

## Programs

### gen-ui-info.c

Generates UI info file (in JSON) containing keyboard layout metadata, keyboard function documentation, and key mappings.

**Dependencies:**
- gcc (for building and preprocessing C files)
- standard C libraries (libc)

**Usage:**
```bash
./gen-ui-info \
  --current-date "2024-01-01 12:00:00-00:00" \
  --git-commit-date "2024-01-01 12:00:00-00:00" \
  --git-commit-id "abc123..." \
  --map-file-path "path/to/firmware.map" \
  --source-code-path "path/to/src" \
  --matrix-file-path "path/to/matrix.h" \
  --layout-file-path "path/to/layout.c"
```

**What it does:**
1. Parses C source files to extract keyboard function documentation
2. Parses matrix.h to extract key position mappings
3. Preprocesses layout.c with `gcc -E` and extracts layout matrices
4. Outputs structured JSON to stdout

### gen-layout.c

Generates a depiction of the layout (in HTML + SVG) from the UI info JSON.

**Dependencies:**
- gcc (for building)
- Template files: gen_layout/template.svg, gen_layout/template.js

**Usage:**
```bash
./gen-layout --ui-info-file "path/to/firmware--ui-info.json"
```

**What it does:**
1. Reads UI info JSON
2. Reads SVG and JS templates
3. Generates an HTML document with embedded SVG layers
4. Substitutes key labels and layer information into templates
5. Outputs complete HTML to stdout

## Building

To build the binaries:

```bash
gcc -o gen-ui-info gen-ui-info.c
gcc -o gen-layout gen-layout.c
```

The root `Makefile` handles building these scripts automatically when running `make dist` or `make scripts`.
