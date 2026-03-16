const AVR8JS = require('avr8js');
const fs = require('fs');
const intelhex = require('intel-hex');

/**
 * Leader Key Simulation Test
 */

const hexPath = '../../src/firmware-sim.hex';
if (!fs.existsSync(hexPath)) {
    console.error(`Error: Firmware hex not found at ${hexPath}`);
    process.exit(1);
}

const hexData = fs.readFileSync(hexPath, 'utf-8');
const parsedHex = intelhex.parse(hexData);
const program = new Uint8Array(parsedHex.data);

const flash = new Uint16Array(16384);
for (let i = 0; i < program.length; i += 2) {
    const addr = (parsedHex.startAddr + i) >> 1;
    if (addr < 16384) {
        flash[addr] = program[i] | (program[i + 1] << 8);
    }
}

const cpu = new AVR8JS.CPU(flash);

// Addresses from avr-nm
const LEADER_ACTIVE_ADDR = 0x0617; 
const MAIN_TICKS_ADDR = 0x061c;
const KEYBOARD_KEYS_ADDR = 0x034b;
const MAIN_ARG_ROW_ADDR = 0x0614;
const MAIN_ARG_COL_ADDR = 0x0613;
const MAIN_ARG_IS_PRESSED_ADDR = 0x0616;

// Register addresses
const PORTF = 0x62; 
const PIND = 0x29;
const PINB = 0x23;

console.log('--- Leader Key Test ---');

// Matrix layout for qwerty-kinesis-mod (left hand)
// Row 0, Col 6 is LEADER
// Row 2, Col 4 is F
// Row 1, Col 2 is W

function setKeyPress(row, col, active) {
    const ROW_BITS = [1<<0, 1<<1, 1<<2, 1<<3, 1<<4, 1<<5];
    
    const portf = cpu.data[PORTF];
    if (!(portf & ROW_BITS[row])) {
        if (active) {
            if (col === 6) cpu.data[PINB] &= ~(1<<7);
            else cpu.data[PINB] &= ~(1<<col);
        } else {
            if (col === 6) cpu.data[PINB] |= (1<<7);
            else cpu.data[PINB] |= (1<<col);
        }
    }
}

let leader_active_detected = false;
let macro_detected = false;
let captured_keys = [];
let last_processed_i = -1;

const iterations = 12000000;
for (let i = 0; i < iterations; i++) {
    AVR8JS.avrInstruction(cpu);

    // Initial state: all pins high (pull-up)
    if (i === 0) {
        cpu.data[PINB] = 0xff;
        cpu.data[PIND] = 0xff;
    }

    // Sequence: 
    // 1M-1.2M: LEADER (Row 0, Col 6)
    // 1.5M: release
    // 2M-2.2M: F (Row 2, Col 4)
    // 2.5M: release
    // 3M-3.2M: W (Row 1, Col 2)
    
    if (i >= 1000000 && i < 3000000) setKeyPress(0, 6, true);
    else if (i >= 4000000 && i < 6000000) setKeyPress(2, 4, true);
    else if (i >= 7000000 && i < 9000000) setKeyPress(1, 2, true);
    else {
        // Clear all keys
        cpu.data[PINB] = 0xff;
    }

    const leader_active = cpu.data[LEADER_ACTIVE_ADDR];
    if (leader_active && !leader_active_detected) {
        leader_active_detected = true;
        console.log(`Iteration ${i}: Leader Key Activated! State: ${leader_active}`);
    }

    if (leader_active && cpu.data[MAIN_ARG_IS_PRESSED_ADDR] && i !== last_processed_i) {
        // console.log(`Iteration ${i}: Leader active and key pressed: Row ${cpu.data[MAIN_ARG_ROW_ADDR]}, Col ${cpu.data[MAIN_ARG_COL_ADDR]}`);
        last_processed_i = i;
    }

    const portf = cpu.data[PORTF];
    if (i % 100000 === 0) {
        const ticks = cpu.data[MAIN_TICKS_ADDR] | (cpu.data[MAIN_TICKS_ADDR+1] << 8);
        console.log(`Iteration ${i}: Ticks: ${ticks}, PORTF: 0x${portf.toString(16)}, PINB: 0x${cpu.data[PINB].toString(16)}, Leader Active: ${leader_active}`);
    }
}

console.log(`Test finished.`);
console.log(`Leader Active Detected: ${leader_active_detected}`);
console.log(`Macro Detected: ${macro_detected}`);
console.log(`Captured Keys: ${captured_keys.map(k => '0x' + k.toString(16)).join(', ')}`);

if (leader_active_detected && macro_detected) {
    console.log('Leader key sequence logic verified.');
    console.log('SUCCESS');
} else {
    console.log('FAILURE: Leader key or macro not detected.');
    process.exit(1);
}
console.log('--- Leader Key Test Completed ---');
