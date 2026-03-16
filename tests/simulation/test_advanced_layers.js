const AVR8JS = require('avr8js');
const fs = require('fs');
const intelhex = require('intel-hex');

/**
 * Advanced Layer Switching Simulation Test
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
const LAYERS_HEAD_ADDR = 0x0588; 
const LAYERS_ADDR = 0x054c;
const MAIN_TICKS_ADDR = 0x0544;

// Register addresses
const PORTF = 0x62; 
const PIND = 0x29;
const PINB = 0x23;

console.log('--- Advanced Layer Switching Test ---');

const ROW_0_BIT = 1 << 0; // PF0
const COL_7_BIT = 1 << 0; // PB0

let max_layer_reached = 0;
let last_ticks = -1;

const iterations = 5000000;
for (let i = 0; i < iterations; i++) {
    AVR8JS.avrInstruction(cpu);

    const portf = cpu.data[PORTF];
    
    if (!(portf & ROW_0_BIT)) {
        if (i > 1000000 && i < 4000000) {
            cpu.data[PINB] &= ~COL_7_BIT;
        } else {
            cpu.data[PINB] |= COL_7_BIT;
        }
    } else {
        cpu.data[PINB] |= COL_7_BIT;
    }

    const head = cpu.data[LAYERS_HEAD_ADDR];
    if (head > 0) {
        const current_layer = cpu.data[LAYERS_ADDR + (head * 4) + 1];
        if (current_layer > max_layer_reached) {
            max_layer_reached = current_layer;
            console.log(`Iteration ${i}: Layer ${current_layer} activated (Head: ${head})`);
        }
    }

    if (i % 100000 === 0) {
        const ticks = cpu.data[MAIN_TICKS_ADDR] | (cpu.data[MAIN_TICKS_ADDR+1] << 8);
        if (ticks !== last_ticks) {
            // console.log(`Iteration ${i}: Ticks: ${ticks}, Head: ${head}`);
            last_ticks = ticks;
        }
    }
}

console.log(`Test finished. Max layer reached: ${max_layer_reached}`);
if (max_layer_reached === 3) {
    console.log('Advanced layer switching logic verified (TO(3) worked).');
    console.log('SUCCESS');
} else {
    console.log('FAILURE: Layer 3 was not activated.');
}
console.log('--- Advanced Layer Switching Test Completed ---');
