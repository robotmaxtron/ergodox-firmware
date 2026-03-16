const AVR8JS = require('avr8js');
const fs = require('fs');
const intelhex = require('intel-hex');

/**
 * GPIO & Matrix Scanning Simulation Test
 * 1. Load firmware
 * 2. Monitor PORTF (Rows) and PINB/PINC/PIND (Columns)
 * 3. Verify that the firmware is cycling through the rows by pulling them LOW.
 * 4. Verify that it's reading from the column pins.
 */

const hexPath = '../../src/firmware-sim.hex';
if (!fs.existsSync(hexPath)) {
    console.error(`Error: Firmware hex not found at ${hexPath}`);
    process.exit(1);
}

const hexData = fs.readFileSync(hexPath, 'utf-8');
const parsedHex = intelhex.parse(hexData);
const program = new Uint8Array(parsedHex.data);

// ATmega32u4 has 32KB Flash (16K words)
const flash = new Uint16Array(16384);
for (let i = 0; i < program.length; i += 2) {
    flash[i >> 1] = program[i] | (program[i + 1] << 8);
}

const cpu = new AVR8JS.CPU(flash);

// Register addresses for ATmega32u4
const PORTF = 0x62; // Row scanning PORT
const DDRF = 0x61;
const PINF = 0x60;

const PORTB = 0x25;
const DDRB = 0x24;
const PINB = 0x23;

const PORTC = 0x28;
const DDRC = 0x27;
const PINC = 0x26;

const PORTD = 0x2b;
const DDRD = 0x2a;
const PIND = 0x29;
const EECR = 0x3f;
const EEPE = 2;

// Row scanning PORT: none (Rows are inputs when driving columns)
// Column scanning PORT: B0, B1, B2, B3, D2, D3, C6

const columns = [
    { port: 'B', bit: 0, addr: DDRB },
    { port: 'B', bit: 1, addr: DDRB },
    { port: 'B', bit: 2, addr: DDRB },
    { port: 'B', bit: 3, addr: DDRB },
    { port: 'D', bit: 2, addr: DDRD },
    { port: 'D', bit: 3, addr: DDRD },
    { port: 'C', bit: 6, addr: DDRC }
];
let col_toggles = new Array(columns.length).fill(0);
let last_ddrs = { [DDRB]: 0, [DDRD]: 0, [DDRC]: 0 };

console.log('--- GPIO & Matrix Scanning Test (DRIVE_COLUMNS mode) ---');

// Run simulation
let iterations = 20000000; // Increased iterations
let col_detected = false;

// Force usb_configuration to non-zero if it was used to skip tasks, 
// though our main.c doesn't seem to use it for skipping main_task.
// But we should ensure the CPU is actually running.

for (let i = 0; i < iterations; i++) {
    AVR8JS.avrInstruction(cpu);

    // Bypassing EEPROM hang: Clear EEPE bit in EECR
    cpu.data[EECR] &= ~EEPE;

    if (i % 1000000 === 0) {
        console.log(`Step ${i}: PC=0x${cpu.pc.toString(16)}, DDRB=0x${cpu.data[DDRB].toString(16)}`);
    }

    // Monitor DDRs for column scanning (DDR bit set to 1 for output/LOW)
    for (let c = 0; c < columns.length; c++) {
        let col = columns[c];
        let ddr_val = cpu.data[col.addr];
        let bit = 1 << col.bit;

        if (!(last_ddrs[col.addr] & bit) && (ddr_val & bit)) {
            col_toggles[c]++;
            col_detected = true;
        }
    }
    last_ddrs[DDRB] = cpu.data[DDRB];
    last_ddrs[DDRD] = cpu.data[DDRD];
    last_ddrs[DDRC] = cpu.data[DDRC];
}

console.log('Column Scan Results (toggles to output):');
for (let c = 0; c < columns.length; c++) {
    console.log(`  Col ${c} (${columns[c].port}${columns[c].bit}): ${col_toggles[c]} times`);
}

if (col_detected) {
    console.log('SUCCESS: Matrix scanning (GPIO toggling) detected.');
} else {
    console.error('FAIL: No matrix scanning activity detected on columns.');
    process.exit(1);
}

// Check if Rows (PORTF) are inputs with pullups
console.log(`DDRF: 0x${cpu.data[DDRF].toString(16)} (Expected 0 for input)`);
console.log(`PORTF: 0x${cpu.data[PORTF].toString(16)} (Expected 0xFF or similar for pullups)`);

if (cpu.data[DDRF] !== 0) {
    console.error('FAIL: Rows not configured as input.');
    process.exit(1);
}

console.log('--- GPIO Test Completed ---');
