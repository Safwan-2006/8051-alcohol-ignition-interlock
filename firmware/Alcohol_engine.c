#include <reg51.h>

// --- LCD Control Pins (Port 2) ---
sbit RS = P2^0;  // Pin 21
sbit RW = P2^1;  // Pin 22
sbit EN = P2^2;  // Pin 23

// --- Output Pins ---
sbit MOTOR_IN1 = P2^3; // Pin 24
sbit LED_RED   = P2^4; // Pin 25
sbit LED_GREEN = P2^5; // Pin 26

// --- Input Pin ---
sbit MQ3_SENSOR = P1^0; // Sensor Output

// Function for delay (Roughly 1ms per unit at 11.0592MHz)
void delay(unsigned int time) {
    unsigned int i, j;
    for(i=0; i<time; i++)
        for(j=0; j<1275; j++);
}

// LCD Command
void lcd_cmd(unsigned char cmd) {
    P3 = cmd;      // Data on Port 3
    RS = 0;        // Command Register
    RW = 0;        // Write
    EN = 1;        // Enable Pulse
    delay(2);      // Increased slightly for stability
    EN = 0;
}

// LCD Data
void lcd_data(unsigned char dat) {
    P3 = dat;      // Data on Port 3
    RS = 1;        // Data Register
    RW = 0;        // Write
    EN = 1;        // Enable Pulse
    delay(2);      // Increased slightly for stability
    EN = 0;
}

// String Print Function
void lcd_print(char *str) {
    while(*str) {
        lcd_data(*str++);
    }
}

// Initialize LCD
void lcd_init() {
    delay(20);     // Give LCD time to boot up
    lcd_cmd(0x38); // 8-bit mode, 2 lines
    lcd_cmd(0x0C); // Display ON, Cursor OFF
    lcd_cmd(0x01); // Clear Display
    delay(5);      // Clear display takes extra time
    lcd_cmd(0x80); // Move to Line 1
}

void main() {
    // 1. Set Directions
    MQ3_SENSOR = 1; // Input Mode
    MOTOR_IN1 = 0;  // Initial Motor State: OFF
    LED_GREEN = 0;
    LED_RED = 0;

    // 2. Init LCD
    lcd_init();
    lcd_print("SYSTEM READY...");
    delay(1500);   // Wait 1.5 seconds so you can actually read the startup message
    lcd_cmd(0x01); // Clear screen
    delay(5);

    while(1) {
        // CHANGED LOGIC: 0 means Alcohol is present on most modules
        if(MQ3_SENSOR == 0) { 
            // --- ALCOHOL DETECTED (UNSAFE) ---
            
            // 1. Stop Motor
            MOTOR_IN1 = 0; 
            
            // 2. Turn OFF Green LED
            LED_GREEN = 0;

            // 3. LCD Message
            lcd_cmd(0x80); // Line 1
            lcd_print("ALCOHOL DETECTED");
            lcd_cmd(0xC0); // Line 2
            lcd_print("ENGINE LOCKED   ");

            // 4. Blink Red LED
            LED_RED = 1;
            delay(100);  // Increased blink time to make it visible
            LED_RED = 0;
            delay(100);  
        } 
        else {
            // --- NO ALCOHOL (SAFE) ---
            
            // 1. Run Motor
            MOTOR_IN1 = 1; 
            
            // 2. Turn ON Green LED
            LED_GREEN = 1;
            
            // 3. Turn OFF Red LED
            LED_RED = 0;

            // 4. LCD Message
            lcd_cmd(0x80); // Line 1
            lcd_print("DRIVER SAFE     ");
            lcd_cmd(0xC0); // Line 2
            lcd_print("ENGINE RUNNING  ");
            
            // ADDED DELAY: Prevents the 8051 from overwhelming the LCD controller
            delay(200); 
        }
    }
}