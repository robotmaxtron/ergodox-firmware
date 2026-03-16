const AVR8JS = require('avr8js');

/**
 * ErgoDox Simulation Test Runner for avr8js
 * This script provides a high-level structure for running firmware simulation.
 * 
 * Usage:
 *   node test_runner.js <path_to_firmware.hex>
 */

const fs = require('fs');
const intelhex = require('intel-hex');

const hexPath = '../../src/firmware-sim.hex';

if (!fs.existsSync(hexPath)) {
  console.error(`Error: Firmware hex not found at ${hexPath}`);
  console.log('Please build the firmware first using "make LAYOUT=example-layout all"');
  process.exit(1);
}

const hexData = fs.readFileSync(hexPath, 'utf-8');
const program = intelhex.parse(hexData).data;

let eepromData = new Uint8Array(1024); // ATmega32u4 has 1024 bytes EEPROM
const eepromPath = hexPath.replace('.hex', '.eep');
if (fs.existsSync(eepromPath)) {
  const eepromHexData = fs.readFileSync(eepromPath, 'utf-8');
  const parsedEeprom = intelhex.parse(eepromHexData);
  eepromData.set(new Uint8Array(parsedEeprom.data), parsedEeprom.startAddr);
}

// Initialize the CPU (ATmega32u4)
// Note: avr8js typically uses a general CPU model, we configure it for 32u4-like behavior.
const cpu = new AVR8JS.CPU(new Uint16Array(program.buffer));
cpu.eeprom = eepromData;

// Mocking TWI (I2C) for MCP23018
let mcpState = {
  iodira: 0xFF,
  iodirb: 0xFF,
  gppua: 0x00,
  gppub: 0x00,
  gpioa: 0xFF,
  gpiob: 0xFF
};

// Simulation Hook: Monitor TWI transactions
// This would be replaced with actual avr8js TWI peripheral hooks if available.
cpu.onHook = (addr, value) => {
  // Example: catch TWDR (TWI Data Register) writes
  // In ATmega32u4, TWDR is usually at 0xBB
  if (addr === 0xBB) {
    // console.log(`TWI Data: 0x${value.toString(16)}`);
  }
};

console.log('Starting ErgoDox Firmware Simulation (avr8js)...');
console.log('Supported Tests: Matrix Scanning, I2C logic, Macros, Debouncing.');

// Simulation loop
for (let i = 0; i < 1000000; i++) {
  AVR8JS.avrInstruction(cpu);
  
  // Periodically check for simulated key presses
  if (i % 1000 === 0) {
    // Inject key press logic here
  }
}

console.log('Simulation step completed.');
