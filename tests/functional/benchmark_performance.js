const AVR8JS = require('avr8js');
const fs = require('fs');
const intelhex = require('intel-hex');

/**
 * Performance Benchmarking Script
 * Measures:
 * 1. Scan Rate (Hz): How many times the matrix is scanned per second of simulated time.
 * 2. Processing Latency: CPU cycles per scan.
 */

const hexPath = './src/firmware-sim.hex';
if (!fs.existsSync(hexPath)) {
    console.error(`Error: Firmware hex not found at ${hexPath}. Please run 'make -C src simulation' first.`);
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

// Addresses from avr-nm (Note: avr-nm gives data addresses with 0x800000 offset for SRAM)
const MAIN_TICKS_ADDR = 0x0528; // main_ticks (uint32_t)
const MAIN_LOOP_ROW_ADDR = 0x0348; // main_loop_row (uint8_t)
const MAIN_MATRIX_ERROR_ADDR = 0x0349; // main_matrix_error_count (uint8_t)
const USB_CONFIGURED_ADDR = 0x034a; // usb_configuration (uint8_t)
const EECR = 0x3f;
const EEPE = 2;

console.log('--- Performance Benchmarking ---');

const TOTAL_CYCLES = 20000000; // 20 million cycles
const CPU_FREQ = 16000000; // 16 MHz

let last_row = 255;
let completed_scans = 0;
let max_ticks = 0;
let max_errors = 0;

// Initialize memory to bypass USB wait
cpu.data[USB_CONFIGURED_ADDR] = 1;

for (let i = 0; i < TOTAL_CYCLES; i++) {
    AVR8JS.avrInstruction(cpu);

    // Ensure USB stays configured and EEPROM hang is bypassed
    cpu.data[USB_CONFIGURED_ADDR] = 1;
    cpu.data[EECR] &= ~EEPE;

    const currentRow = cpu.data[MAIN_LOOP_ROW_ADDR];
    const currentErrors = cpu.data[MAIN_MATRIX_ERROR_ADDR];
    if (currentErrors > max_errors) max_errors = currentErrors;
    
    // Detect scan completion
    // main_loop_row goes from 0 to 5 (KB_ROWS-1).
    if (currentRow === 0 && last_row === 5) {
        completed_scans++;
    }
    last_row = currentRow;

    // Track total ticks to ensure it's moving
    const currentTicks = cpu.data[MAIN_TICKS_ADDR] | 
                        (cpu.data[MAIN_TICKS_ADDR+1] << 8) |
                        (cpu.data[MAIN_TICKS_ADDR+2] << 16) |
                        (cpu.data[MAIN_TICKS_ADDR+3] << 24);
    if (currentTicks > max_ticks) max_ticks = currentTicks;
}

const final_ticks = max_ticks;

console.log(`Results after ${TOTAL_CYCLES.toLocaleString()} CPU cycles:`);
console.log(`Total Main Ticks: ${final_ticks}`);
console.log(`Total Matrix Errors: ${max_errors}`);
console.log(`Completed Full Scans: ${completed_scans}`);

console.log(`----------------------------------`);
if (completed_scans > 0) {
    const cycles_per_scan = TOTAL_CYCLES / completed_scans;
    const simulated_time_s = TOTAL_CYCLES / CPU_FREQ;
    const scan_rate_hz = completed_scans / simulated_time_s;

    console.log(`Average CPU Cycles per Scan: ${cycles_per_scan.toFixed(2)}`);
    console.log(`Estimated Scan Rate: ${scan_rate_hz.toFixed(2)} Hz`);
    console.log(`Simulated Time: ${simulated_time_s.toFixed(4)} s`);
} else {
    console.log('No scans completed.');
    if (final_ticks > 0) {
        const cycles_per_tick = TOTAL_CYCLES / final_ticks;
        console.log(`Average CPU Cycles per Main Tick: ${cycles_per_tick.toFixed(2)}`);
    }
}
console.log(`----------------------------------`);

// Consider it a success if at least main_ticks progressed
if (final_ticks === 0) {
    console.error('FAIL: No progress detected (main_ticks is 0).');
    process.exit(1);
}

process.exit(0);
