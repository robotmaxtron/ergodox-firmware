// gen-ui-info generates UI info file (in JSON)
//
// Copyright (c) 2012 Max Whittingham <max.whittingham@gmail.com>
// Released under The MIT License (MIT) (see "license.md")
// Project located at <https://github.com/robotmaxtron/ergodox-firmware>

package main

import (
	"encoding/json"
	"flag"
	"fmt"
	"os"
	"os/exec"
	"path/filepath"
	"regexp"
	"strings"
)

const formatDescription = `/* ----------------------------------------------------------------------------
 * Version 0
 * ----------------------------------------------------------------------------
 * Hopefully the add-hoc conventions are clear enough...  I didn't feel like
 * investing the time in making it a real JSON Schema when there aren't many
 * validators, and the most current completed draft at the moment (draft 3) is
 * expired...
 * ----------------------------------------------------------------------------
 * Please note that in general, fields may be added without changing the
 * version number, and that programs using this format are not required to fill
 * (or read) any of the given fields.
 * ------------------------------------------------------------------------- */

var ui_info = {
    ".meta-data": {                    // for the JSON file
        "version": "<number>",
        "date-generated": "<string>",  // format: RFC 3339
		"description": "<string>",
    },
    "keyboard-functions": {
        "<(function name)>": {
            "position": "<number>",  // as given by the .map file
            "length": "<number>",    // as given by the .map file
            "comments": {
                "name": "<string>",  // more user friendly name
                "description": "<string>",
                "notes": [
                    "<string>",
                    "..."
                ],
                "..."
            }
        },
        "..."
    },
    "layout-matrices": {
        "<(matrix name)>": {
            "position": "<number>",  // as given by the .map file
            "length": "<number>"     // as given by the .map file
        },
        "..."
    },
    "mappings": {
        /*
         * The mappings prefixed with 'matrix' have their elements in the same
         * order as the .hex file (whatever order that is).  The mappings
         * prefixed with 'physical' will have their elements in an order
         * corresponding to thier physical position on the keyboard.  You can
         * convert between the two using the relative positions of the key-ids
         * in 'physical-positions' and 'matrix-positions'.
         *
         * The current order of 'physical' mappings is:
         * --------------------------------------------
         * // left hand, spatial positions
         * 00, 01, 02, 03, 04, 05, 06,
         * 07, 08, 09, 10, 11, 12, 13,
         * 14, 15, 16, 17, 18, 19,
         * 20, 21, 22, 23, 24, 25, 26,
         * 27, 28, 29, 30, 31,
         *                     32, 33,
         *                     34, 35, 36,
         *                     37, 38, 39,

         * // right hand, spatial positions
         *     40, 41, 42, 43, 44, 45, 46,
         *     47, 48, 49, 50, 51, 52, 53,
         *         54, 55, 56, 57, 58, 59,
         *     60, 61, 62, 63, 64, 65, 66,
         *             67, 68, 69, 70, 71,
         *     72, 73,
         * 74, 75, 76,
         * 77, 78, 79,
         * --------------------------------------------
         */

        "physical-positions": [  // list of key-ids
            "<string>", "..."
        ],
        "matrix-positions": [    // list of key-ids
            "<string>", "..."
        ],
        "matrix-layout": [
            [  // begin layer
                [  // begin key
                    "<number>",  // keycode
                    "<string>",  // press function name (ex: 'kbfun_...')
                    "<string>"   // release function name (ex: 'NULL')
                ],
                "..."  // more keys
            ],
            "..."  // more layers
        ]
    },
    "miscellaneous": {
        "git-commit-date": "<string>",  // format: RFC 3339
        "git-commit-id": "<string>",
        "number-of-layers": "<number>"
    }
}`

type Metadata struct {
	Version       int    `json:"version"`
	DateGenerated string `json:"date-generated"`
	Description   string `json:"description"`
}

type Comments struct {
	Name        string   `json:"name,omitempty"`
	Description string   `json:"description,omitempty"`
	Notes       []string `json:"notes,omitempty"`
}

type KeyboardFunction struct {
	Comments Comments `json:"comments"`
}

type Mappings struct {
	PhysicalPositions []string        `json:"physical-positions"`
	MatrixPositions   []string        `json:"matrix-positions"`
	MatrixLayout      [][][]any       `json:"matrix-layout"`
}

type Miscellaneous struct {
	GitCommitDate string `json:"git-commit-date"`
	GitCommitID   string `json:"git-commit-id"`
}

type UIInfo struct {
	MetaData           Metadata                    `json:".meta-data"`
	KeyboardFunctions  map[string]KeyboardFunction `json:"keyboard-functions"`
	Mappings           Mappings                    `json:"mappings"`
	Miscellaneous      Miscellaneous               `json:"miscellaneous"`
}

func genStatic(currentDate, gitCommitDate, gitCommitID string) UIInfo {
	return UIInfo{
		MetaData: Metadata{
			Version:       0,
			DateGenerated: currentDate,
			Description:   formatDescription,
		},
		KeyboardFunctions: make(map[string]KeyboardFunction),
		Miscellaneous: Miscellaneous{
			GitCommitDate: gitCommitDate,
			GitCommitID:   gitCommitID,
		},
	}
}

func parseComments(comments string) Comments {
	var result Comments

	lines := strings.Split(comments, "\n")
	var field string
	var value strings.Builder

	addField := func() {
		if field == "" {
			return
		}

		val := strings.TrimSpace(value.String())

		switch field {
		case "name":
			if result.Name == "" {
				result.Name = val
			}
		case "description":
			if result.Description == "" {
				result.Description = val
			}
		case "note":
			result.Notes = append(result.Notes, val)
		default:
			// Other fields could be added as notes
			result.Notes = append(result.Notes, val)
		}
	}

	for _, line := range lines {
		line = strings.TrimSpace(line)

		if matches := regexp.MustCompile(`^\[.*\]$`).FindString(line); matches != "" {
			addField()
			field = line[1 : len(line)-1]
			value.Reset()
		} else {
			if value.Len() > 0 && strings.HasSuffix(value.String(), ".") {
				value.WriteString(" ")
			}
			value.WriteString(" ")
			value.WriteString(line)
		}
	}

	addField()

	return result
}

func readComments(lines []string, idx *int) string {
	var comments []string

	for *idx < len(lines) {
		line := strings.TrimSpace(lines[*idx])
		if line == "*/" {
			*idx++
			break
		}
		// Remove leading comment markers
		line = strings.TrimPrefix(line, "*")
		line = strings.TrimSpace(line)
		comments = append(comments, line)
		*idx++
	}

	return strings.Join(comments, "\n")
}

func findKeyboardFunctions(sourceCodePath string) (map[string]KeyboardFunction, error) {
	result := make(map[string]KeyboardFunction)

	err := filepath.Walk(sourceCodePath, func(path string, info os.FileInfo, err error) error {
		if err != nil {
			return err
		}

		if info.IsDir() || !strings.HasSuffix(path, ".c") {
			return nil
		}

		content, err := os.ReadFile(path)
		if err != nil {
			return err
		}

		lines := strings.Split(string(content), "\n")
		var comments string

		for i := 0; i < len(lines); i++ {
			line := lines[i]

			if strings.TrimSpace(line) == "/*" {
				comments = readComments(lines, &i)
			} else if matches := regexp.MustCompile(`void\s+(kbfun_\S+)\s*\(void\)`).FindStringSubmatch(line); len(matches) > 1 {
				funcName := matches[1]
				result[funcName] = KeyboardFunction{
					Comments: parseComments(comments),
				}
				comments = ""
			}
		}

		return nil
	})

	return result, err
}

func parseMatrixFile(matrixFilePath string) (Mappings, error) {
	content, err := os.ReadFile(matrixFilePath)
	if err != nil {
		return Mappings{}, err
	}

	// Find the whole 'KB_MATRIX_LAYER' macro
	re := regexp.MustCompile(`#define\s+KB_MATRIX_LAYER\s*\(([^)]+)\)[^{]*\{\{([^#]+)\}\}`)
	matches := re.FindStringSubmatch(string(content))

	if len(matches) < 3 {
		return Mappings{}, fmt.Errorf("could not find KB_MATRIX_LAYER macro")
	}

	// Extract physical positions (parameter names)
	physicalRe := regexp.MustCompile(`k..`)
	physicalPositions := physicalRe.FindAllString(matches[1], -1)

	// Extract matrix positions
	matrixPositions := physicalRe.FindAllString(matches[2], -1)

	// Also find "na" (not applicable) entries
	naRe := regexp.MustCompile(`k..|na`)
	matrixPositions = naRe.FindAllString(matches[2], -1)

	return Mappings{
		PhysicalPositions: physicalPositions,
		MatrixPositions:   matrixPositions,
	}, nil
}

func parseLayoutFile(layoutFilePath string) ([][][]any, error) {
	// Run gcc preprocessor
	cmd := exec.Command("gcc", "-E", layoutFilePath)
	output, err := cmd.Output()
	if err != nil {
		return nil, err
	}

	preprocessed := string(output)

	// Find each whole '_kb_layout*' matrix definition
	re := regexp.MustCompile(`(_kb_layout\w*)[^=]*=((?:[^{}]*\{){3}[^=]*(?:[^{}]*\}){3})`)
	matches := re.FindAllStringSubmatch(preprocessed, -1)

	if len(matches) == 0 {
		return nil, fmt.Errorf("could not find layout matrices")
	}

	layout := make(map[string][][]string)

	for _, match := range matches {
		name := match[1]
		matrix := match[2]

		// Find each whole layer
		layerRe := regexp.MustCompile(`(?:[^{}]*\{){2}((?:[^}]|\}\s*,)+)(?:[^{}]*\}){2}`)
		layerMatches := layerRe.FindAllStringSubmatch(matrix, -1)

		var layers [][]string
		for _, layerMatch := range layerMatches {
			// Find all numbers and function pointers
			elementRe := regexp.MustCompile(`[x0-9A-Fa-f]+|&\w+|NULL`)

			// Replace '((void *) 0)' with 'NULL'
			layerText := regexp.MustCompile(`\(\s*\(\s*void\s*\*\s*\)\s*0\s*\)`).ReplaceAllString(layerMatch[1], "NULL")

			elements := elementRe.FindAllString(layerText, -1)
			layers = append(layers, elements)
		}

		layout[name] = layers
	}

	// Process the layout data
	codeLayout := layout["_kb_layout"]
	pressLayout := layout["_kb_layout_press"]
	releaseLayout := layout["_kb_layout_release"]

	if len(codeLayout) != len(pressLayout) || len(codeLayout) != len(releaseLayout) {
		return nil, fmt.Errorf("layout matrices have different layer counts")
	}

	var result [][][]any

	for i := 0; i < len(codeLayout); i++ {
		codes := codeLayout[i]
		presses := pressLayout[i]
		releases := releaseLayout[i]

		if len(codes) != len(presses) || len(codes) != len(releases) {
			return nil, fmt.Errorf("layer %d has mismatched key counts", i)
		}

		var layer [][]any
		for j := 0; j < len(codes); j++ {
			// Parse the code as a number
			var code any
			if strings.HasPrefix(codes[j], "0x") || strings.HasPrefix(codes[j], "0X") {
				var num int64
				fmt.Sscanf(codes[j], "%x", &num)
				code = num
			} else {
				var num int64
				fmt.Sscanf(codes[j], "%d", &num)
				code = num
			}

			// Clean up function names
			press := strings.TrimPrefix(presses[j], "&")
			release := strings.TrimPrefix(releases[j], "&")

			layer = append(layer, []any{code, press, release})
		}

		result = append(result, layer)
	}

	return result, nil
}

func genMappings(matrixFilePath, layoutFilePath string) (Mappings, error) {
	mappings, err := parseMatrixFile(matrixFilePath)
	if err != nil {
		return Mappings{}, err
	}

	matrixLayout, err := parseLayoutFile(layoutFilePath)
	if err != nil {
		return Mappings{}, err
	}

	mappings.MatrixLayout = matrixLayout

	return mappings, nil
}

func main() {
	currentDate := flag.String("current-date", "", "Current date in RFC 3339 format")
	gitCommitDate := flag.String("git-commit-date", "", "Git commit date in RFC 3339 format")
	gitCommitID := flag.String("git-commit-id", "", "Git commit ID")
	mapFilePath := flag.String("map-file-path", "", "Path to the .map file")
	sourceCodePath := flag.String("source-code-path", "", "Path to the source code directory")
	matrixFilePath := flag.String("matrix-file-path", "", "Path to the matrix file")
	layoutFilePath := flag.String("layout-file-path", "", "Path to the layout file")

	flag.Parse()

	if *currentDate == "" || *gitCommitDate == "" || *gitCommitID == "" ||
		*mapFilePath == "" || *sourceCodePath == "" || *matrixFilePath == "" || *layoutFilePath == "" {
		flag.Usage()
		os.Exit(1)
	}

	// Make paths absolute
	var err error
	*sourceCodePath, err = filepath.Abs(*sourceCodePath)
	if err != nil {
		fmt.Fprintf(os.Stderr, "Error: %v\n", err)
		os.Exit(1)
	}
	*matrixFilePath, err = filepath.Abs(*matrixFilePath)
	if err != nil {
		fmt.Fprintf(os.Stderr, "Error: %v\n", err)
		os.Exit(1)
	}
	*layoutFilePath, err = filepath.Abs(*layoutFilePath)
	if err != nil {
		fmt.Fprintf(os.Stderr, "Error: %v\n", err)
		os.Exit(1)
	}

	// Generate UI info
	uiInfo := genStatic(*currentDate, *gitCommitDate, *gitCommitID)

	// Find keyboard functions
	functions, err := findKeyboardFunctions(*sourceCodePath)
	if err != nil {
		fmt.Fprintf(os.Stderr, "Error finding keyboard functions: %v\n", err)
		os.Exit(1)
	}
	uiInfo.KeyboardFunctions = functions

	// Generate mappings
	mappings, err := genMappings(*matrixFilePath, *layoutFilePath)
	if err != nil {
		fmt.Fprintf(os.Stderr, "Error generating mappings: %v\n", err)
		os.Exit(1)
	}
	uiInfo.Mappings = mappings

	// Output JSON
	encoder := json.NewEncoder(os.Stdout)
	encoder.SetIndent("", "    ")
	if err := encoder.Encode(uiInfo); err != nil {
		fmt.Fprintf(os.Stderr, "Error encoding JSON: %v\n", err)
		os.Exit(1)
	}
}
