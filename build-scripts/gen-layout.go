// gen-layout generates a depiction of the layout (in html + svg)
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
	"path/filepath"
	"regexp"
	"strconv"
	"strings"
)

type UIInfo struct {
	Mappings struct {
		MatrixPositions []string        `json:"matrix-positions"`
		MatrixLayout    [][][]any `json:"matrix-layout"`
	} `json:"mappings"`
	Miscellaneous struct {
		GitCommitDate string `json:"git-commit-date"`
		GitCommitID   string `json:"git-commit-id"`
	} `json:"miscellaneous"`
}

var keycodeToString = map[int64]string{
	0x01: "Error",  // ErrorRollOver
	0x02: "POSTFail",
	0x03: "Error",  // ErrorUndefined
	0x04: "a A",
	0x05: "b B",
	0x06: "c C",
	0x07: "d D",
	0x08: "e E",
	0x09: "f F",
	0x0A: "g G",
	0x0B: "h H",
	0x0C: "i I",
	0x0D: "j J",
	0x0E: "k K",
	0x0F: "l L",
	0x10: "m M",
	0x11: "n N",
	0x12: "o O",
	0x13: "p P",
	0x14: "q Q",
	0x15: "r R",
	0x16: "s S",
	0x17: "t T",
	0x18: "u U",
	0x19: "v V",
	0x1A: "w W",
	0x1B: "x X",
	0x1C: "y Y",
	0x1D: "z Z",
	0x1E: "1 !",
	0x1F: "2 @",
	0x20: "3 #",
	0x21: "4 $",
	0x22: "5 %",
	0x23: "6 ^",
	0x24: "7 &",
	0x25: "8 *",
	0x26: "9 (",
	0x27: "0 )",
	0x28: "Return",
	0x29: "Esc",
	0x2A: "Backspace",
	0x2B: "Tab",
	0x2C: "Space",
	0x2D: "- _",
	0x2E: "= +",
	0x2F: "[ {",
	0x30: "] }",
	0x31: "\\ |",
	0x32: "# ~",
	0x33: "; :",
	0x34: "' \"",
	0x35: "` ~",
	0x36: ", <",
	0x37: ". >",
	0x38: "/ ?",
	0x39: "Caps",
	0x3A: "F1",
	0x3B: "F2",
	0x3C: "F3",
	0x3D: "F4",
	0x3E: "F5",
	0x3F: "F6",
	0x40: "F7",
	0x41: "F8",
	0x42: "F9",
	0x43: "F10",
	0x44: "F11",
	0x45: "F12",
	0x46: "PrintScreen",
	0x47: "ScrollLock",
	0x48: "Pause",
	0x49: "Ins",  // Insert
	0x4A: "Hm",  // Home
	0x4B: "Pg\u2191",  // up arrow
	0x4C: "Delete",
	0x4D: "End",
	0x4E: "Pg\u2193",  // down arrow
	0x4F: "\u2192",  // right arrow
	0x50: "\u2190",  // left arrow
	0x51: "\u2193",  // down arrow
	0x52: "\u2191",  // up arrow

	0x53: "Num",
	0x54: "/",
	0x55: "*",
	0x56: "-",
	0x57: "+",
	0x58: "Enter",
	0x59: "1 End",
	0x5A: "2 \u2193",  // down arrow
	0x5B: "3 Pg\u2193",  // down arrow
	0x5C: "4 \u2190",  // left arrow
	0x5D: "5",
	0x5E: "6 \u2192",  // right arrow
	0x5F: "7 Hm",  // Home
	0x60: "8 \u2191",  // up arrow
	0x61: "9 Pg\u2191",  // up arrow
	0x62: "0 Ins",  // Insert
	0x63: ". Del",

	0x64: "\\ |",
	0x65: "App",
	0x66: "Power",

	0x67: "=",

	0x68: "F13",
	0x69: "F14",
	0x6A: "F15",
	0x6B: "F16",
	0x6C: "F17",
	0x6D: "F18",
	0x6E: "F19",
	0x6F: "F20",
	0x70: "F21",
	0x71: "F22",
	0x72: "F23",
	0x73: "F24",
	0x74: "Exec",
	0x75: "Help",
	0x76: "Menu",
	0x77: "Select",
	0x78: "Stop",
	0x79: "Again",
	0x7A: "Undo",
	0x7B: "Cut",
	0x7C: "Copy",
	0x7D: "Paste",
	0x7E: "Find",
	0x7F: "Mute",
	0x80: "VolUp",
	0x81: "VolDown",
	0x82: "LockingCapsLock",
	0x83: "LockingNumLock",
	0x84: "LockingScrollLock",

	0x85: ",",
	0x86: "=",

	0x87: "Int1",
	0x88: "Int2",
	0x89: "Int3",
	0x8A: "Int4",
	0x8B: "Int5",
	0x8C: "Int6",
	0x8D: "Int7",
	0x8E: "Int8",
	0x8F: "Int9",
	0x90: "LANG1",
	0x91: "LANG2",
	0x92: "LANG3",
	0x93: "LANG4",
	0x94: "LANG5",
	0x95: "LANG6",
	0x96: "LANG7",
	0x97: "LANG8",
	0x98: "LANG9",
	0x99: "AlternateErase",
	0x9A: "SysReq_Attention",
	0x9B: "Cancel",
	0x9C: "Clear",
	0x9D: "Prior",
	0x9E: "Return",
	0x9F: "Separator",
	0xA0: "Out",
	0xA1: "Oper",
	0xA2: "Clear_Again",
	0xA3: "CrSel_Props",
	0xA4: "ExSel",

	0xB0: "00",
	0xB1: "000",

	0xB2: "Thousands_Sep",
	0xB3: "Decimal_Sep",
	0xB4: "$",
	0xB5: "Currency_Subunit",

	0xB6: "(",
	0xB7: ")",
	0xB8: "{",
	0xB9: "}",

	0xBA: "Tab",
	0xBB: "Backspace",
	0xBC: "A",
	0xBD: "B",
	0xBE: "C",
	0xBF: "D",
	0xC0: "E",
	0xC1: "F",
	0xC2: "XOR",
	0xC3: "^",
	0xC4: "%",
	0xC5: "<",
	0xC6: ">",
	0xC7: "&",
	0xC8: "&&",
	0xC9: "|",
	0xCA: "||",
	0xCB: ":",
	0xCC: "#",
	0xCD: "Space",
	0xCE: "@",
	0xCF: "!",
	0xD0: "Mem_Store",
	0xD1: "Mem_Recall",
	0xD2: "Mem_Clear",
	0xD3: "Mem_+",
	0xD4: "Mem_-",
	0xD5: "Mem_*",
	0xD6: "Mem_/",
	0xD7: "+-",
	0xD8: "Clear",
	0xD9: "ClearEntry",
	0xDA: "Binary",
	0xDB: "Octal",
	0xDC: ".",
	0xDD: "Hexadecimal",

	0xE0: "L-Ctrl",
	0xE1: "L-Shift",
	0xE2: "L-Alt",
	0xE3: "L-GUI",
	0xE4: "R-Ctrl",
	0xE5: "R-Shift",
	0xE6: "R-Alt",
	0xE7: "R-GUI",
}

func getKeyLabel(code int64, press, release string) string {
	if press == "kbfun_transparent" {
		return ""
	} else if press == "kbfun_shift_press_release" {
		if label, ok := keycodeToString[code]; ok {
			return "sh " + label
		}
		return "[n/a]"
	} else if press == "kbfun_jump_to_bootloader" {
		return "[btldr]"
	} else if press == "NULL" && release == "NULL" {
		return "(null)"
	} else if strings.Contains(press, "numpad") || strings.Contains(release, "numpad") {
		return "[num]"
	} else if strings.Contains(press, "layer") || strings.Contains(release, "layer") {
		// Extract layer number
		re := regexp.MustCompile(`\d+`)
		matches := re.FindAllString(press+release, -1)
		if len(matches) > 0 {
			layerNum := matches[0]
			result := "la " + layerNum + " "
			if strings.Contains(press, "push") || strings.Contains(release, "push") {
				result += "+"
			}
			if strings.Contains(press, "pop") || strings.Contains(release, "pop") {
				result += "-"
			}
			result += " " + strconv.FormatInt(code, 10)
			return result
		}
		return "[layer]"
	} else {
		if label, ok := keycodeToString[code]; ok {
			return label
		}
		return "[n/a]"
	}
}

func main() {
	uiInfoFile := flag.String("ui-info-file", "", "Path to UI info JSON file")
	flag.Parse()

	if *uiInfoFile == "" {
		flag.Usage()
		os.Exit(1)
	}

	// Normalize path
	var err error
	*uiInfoFile, err = filepath.Abs(*uiInfoFile)
	if err != nil {
		fmt.Fprintf(os.Stderr, "Error: %v\n", err)
		os.Exit(1)
	}

	// Read template files
	templateSVGPath := filepath.Join("build-scripts", "gen_layout", "template.svg")
	templateJSPath := filepath.Join("build-scripts", "gen_layout", "template.js")

	templateSVG, err := os.ReadFile(templateSVGPath)
	if err != nil {
		fmt.Fprintf(os.Stderr, "Error reading template SVG: %v\n", err)
		os.Exit(1)
	}

	templateJS, err := os.ReadFile(templateJSPath)
	if err != nil {
		fmt.Fprintf(os.Stderr, "Error reading template JS: %v\n", err)
		os.Exit(1)
	}

	// Read UI info
	uiInfoData, err := os.ReadFile(*uiInfoFile)
	if err != nil {
		fmt.Fprintf(os.Stderr, "Error reading UI info: %v\n", err)
		os.Exit(1)
	}

	var info UIInfo
	if err := json.Unmarshal(uiInfoData, &info); err != nil {
		fmt.Fprintf(os.Stderr, "Error parsing UI info: %v\n", err)
		os.Exit(1)
	}

	// Generate HTML prefix
	prefix := fmt.Sprintf(`<?xml version="1.0" encoding="UTF-8" standalone="no"?>
<html>

<head>
  <script>
%s
  </script>
</head>

<body>

<h1>Firmware Layout</h1>

<ul>
  <li>git commit date:
  <code>%s</code></li>
  <li>git commit id:
  <code>%s</code></li>
</ul>

<h2>Notes</h2>

<ul>
  <li>Layer keys are labeled e.g. <code>la 2 +- 2</code>
  <ul>
	<li><code>la</code> is for "layer"</li>
	<li><code>2</code> indicates that the second pair of push|pop functions is
	being used (differently numbered pairs won't interfere with each
	other)</li>
	<li><code>+</code> indicates that the layer is being "pushed" onto the
	stack at some point, either when the key is pressed or when it is
	released</li>
	<li><code>-</code> indicates that the layer is being "popped" off of the
	stack at some point</li>
	<li>the last <code>2</code> indicates the layer-number that will be
	activated on "push".</li>
  </ul>
  See the project 'readme.md' file on <a
  href='https://github.com/robotmaxtron/ergodox-firmware'>the github page</a> as a
  starting point for learning more about how this firmware implements
  layers.</li>
  <br>
  <li>Shifted keys are labeled with an <code>sh</code> at the beginning.  This
  indicates that a 'Shift' is generated with that keypress, the same as if you
  had held down 'Shift', and pressed that key.</li>
  <br>
  <li><code>(null)</code> indicates that no keypress or keyrelease will be
  generated for that key, on that layer.</li>
  <br>
  <li>Blank keys indicate "transparency": if you press that key on that layer,
  the key will act as if it was on whatever layer is active below the current
  one.</li>
  <br>
  <li>Some keys may be labled with special functions (like
  <code>[btldr]</code>, which tells the Teensy to wait for the host to send it
  a new firmware).</li>
</ul>

<br>
`, string(templateJS), info.Miscellaneous.GitCommitDate, info.Miscellaneous.GitCommitID)

	suffix := `</body>
</html>
`

	// Generate SVG for each layer
	var mainDoc strings.Builder

	for layerNum, layer := range info.Mappings.MatrixLayout {
		svg := string(templateSVG)

		// Substitute key labels
		for i, name := range info.Mappings.MatrixPositions {
			if i >= len(layer) {
				break
			}

			key := layer[i]
			if len(key) != 3 {
				continue
			}

			// Extract code, press, release
			var code int64
			switch v := key[0].(type) {
			case float64:
				code = int64(v)
			case int64:
				code = v
			case int:
				code = int64(v)
			}

			press, _ := key[1].(string)
			release, _ := key[2].(string)

			replace := getKeyLabel(code, press, release)

			// Replace key label in SVG
			svg = regexp.MustCompile(fmt.Sprintf(`>%s<`, regexp.QuoteMeta(name))).ReplaceAllString(svg, fmt.Sprintf(`>%s<`, replace))

			// Replace onclick handler
			svg = regexp.MustCompile(fmt.Sprintf(`\('(%s.*)'\)`, regexp.QuoteMeta(name))).ReplaceAllString(svg, fmt.Sprintf(`('$1', %d)`, layerNum))
		}

		// Change font size
		svg = strings.ReplaceAll(svg, "22.5px", "15px")

		mainDoc.WriteString(fmt.Sprintf("<h2>Layer %d</h2>\n%s", layerNum, svg))
	}

	// Output complete HTML
	fmt.Print(prefix)
	fmt.Print(mainDoc.String())
	fmt.Print(suffix)
}
