/*
 * Project: Smart Crop Protection System
 * Microcontroller: PIC16F877A
 * Compiler: MikroC PRO for PIC
 * Description: Detects animal intrusion using a PIR sensor, triggers a buzzer alarm,
 *              displays status on a 16x2 LCD, and sends an SMS alert via GSM (SIM900A).
 */

// Pin Definitions
sbit buzz at RB0_bit;
sbit PIR at RD0_bit;

// LCD Module Connections
sbit LCD_RS at RB2_bit;
sbit LCD_EN at RB3_bit;
sbit LCD_D4 at RB4_bit;
sbit LCD_D5 at RB5_bit;
sbit LCD_D6 at RB6_bit;
sbit LCD_D7 at RB7_bit;

sbit LCD_RS_Direction at TRISB2_bit;
sbit LCD_EN_Direction at TRISB3_bit;
sbit LCD_D4_Direction at TRISB4_bit;
sbit LCD_D5_Direction at TRISB5_bit;
sbit LCD_D6_Direction at TRISB6_bit;
sbit LCD_D7_Direction at TRISB7_bit;

// Global Variables
int set = 0;
int k, j = 0;
int b = 0;
int rev = 0;
int index = 0;
char i;

unsigned char config[] = "This number is configured.";
unsigned char alert[]  = "Alert!! ANIMALS DETECTED";
unsigned char msg[]    = "AT+CMGS=\"";
char ok[]              = "OK";
unsigned char admin_no[15];
unsigned char temp[35];

// Function Prototypes
void wait_cal();
void get_admin();
void sendsms(char *a);
void init_gsm();

// Helper function to print constant strings to LCD
void Lcd_COut(char row, char col, const char *cptr) {
    char chr = 0;
    Lcd_Out(row, col, &chr);
    for (; (chr = *cptr) != 0; ++cptr) {
        Lcd_Chr_CP(chr);
    }
}

// Helper function to write constant strings to UART
void UART1_Write_CText(const char *cptr) {
    char chr;
    for (; (chr = *cptr) != 0; ++cptr) {
        UART1_Write(chr);
    }
}

// Initialize GSM Module
void init_gsm() {
    Lcd_Cmd(_LCD_CLEAR);
    Lcd_COut(1, 1, "Initializing..");
    Delay_ms(15000);

a1:
    UART1_Write_CText("ATE0\r\n");
    Delay_ms(500);
    UART1_Write_CText("AT\r\n");
    Delay_ms(500);
    UART1_Write_CText("AT+CMGF=1\r\n");

    while (1) {
        b++;
        if (b > 8000 && UART1_Data_Ready() == 0) {
            Lcd_Cmd(_LCD_CLEAR);
            b = 0;
            Lcd_COut(2, 1, "Check Connection");
            Delay_ms(1000);
            goto a1;
        }

        while (UART1_Data_Ready() == 1) {
            i = UART1_Read();
            if (index == 2) {
                rev = 1;
                temp[index] = '\0';
                index = 0;
            }
            if ((i != '\r') && (i != '\n')) {
                temp[index] = i;
                index++;
            }
        }

        if (rev == 1) {
            rev = 0;
            if (!(strcmp(temp, ok))) {
                Lcd_Cmd(_LCD_CLEAR);
                Lcd_COut(2, 1, "GSM Connected");
                Delay_ms(1000);
                break;
            } else {
                Lcd_Cmd(_LCD_CLEAR);
                Lcd_Out(1, 1, temp);
                Lcd_COut(2, 1, "Connection failed");
                Delay_ms(1000);
                goto a1;
            }
        }
    }
}

// Extract Admin Phone Number from Incoming Call Caller ID
void get_admin() {
    k = j = 0;
    while (1) {
        if (temp[j] == '"') {
            j++;
            while (temp[j] != '"') {
                admin_no[k] = temp[j];
                j++;
                k++;
            }
            admin_no[k] = '\0';
            break;
        }
        j++;
    }
    Ltrim(admin_no);
    Rtrim(admin_no);
}

// Wait for an Incoming Call to Register the Farmer's Number
void wait_cal() {
    while (1) {
        while (UART1_Data_Ready() == 0);
        while (UART1_Data_Ready() == 1) {
            k = UART1_Read();
            if (index == 35) {
                UART1_Write_CText("ATH\r\n");
                rev = 1;
                break;
            }
            if ((k != '\n') && (k != '\r')) {
                temp[index] = k;
                index++;
            }
        }

        if (rev == 1) {
            rev = 0;
            temp[index] = '\0';
            index = 0;
            get_admin();
            Lcd_Cmd(_LCD_CLEAR);
            Lcd_Out(1, 1, "Receiving call..");
            Lcd_Out(2, 1, admin_no);
            Delay_ms(2000);
            break;
        }
    }
}

// Send SMS Alert via GSM Module
void sendsms(char *a) {
    char d = 0;
    Lcd_Cmd(_LCD_CLEAR);
    Lcd_COut(1, 1, "SENDING SMS TO");
    Lcd_Out(2, 1, admin_no);

    UART1_Write_Text(msg);
    if (admin_no[0] != '+') {
        UART1_Write('+');
    }
    UART1_Write_Text(admin_no);
    UART1_Write('"');
    UART1_Write(0x0D); // Carriage Return
    Delay_ms(100);

    for (; (d = *a) != 0; ++a) {
        UART1_Write(d);
    }

    UART1_Write(0x1A); // Ctrl+Z to send SMS
    Delay_ms(500);
    UART1_Write(0x0D);

    Lcd_Cmd(_LCD_CLEAR);
    Lcd_COut(1, 1, "MESSAGE SENT");
    Delay_ms(5000);
}

// Main Program
void main() {
    TRISB.F0 = 0; // Set RB0 as output (Buzzer)
    buzz = 0;

    TRISD.F0 = 1; // Set RD0 as input (PIR Sensor)
    PIR = 0;

    UART1_Init(9600);
    Lcd_Init();
    Lcd_Cmd(_LCD_CLEAR);
    Lcd_Cmd(_LCD_CURSOR_OFF);
    Delay_ms(1000);

    init_gsm();

    Lcd_Cmd(_LCD_CLEAR);
    Lcd_COut(1, 1, "WAITING FOR CALL");
    wait_cal();
    sendsms(config);

    Lcd_COut(1, 1, "   SMART CROP   ");
    Lcd_COut(2, 1, "   PROTECTION   ");
    Delay_ms(2000);

    while (1) {
        Lcd_Cmd(_LCD_CLEAR);

        if (PIR == 1) {
            Lcd_Cmd(_LCD_CLEAR);
            Lcd_COut(1, 1, "    ALERT!!!    ");
            Lcd_COut(2, 1, "ANIMALS DETECTED");
            buzz = 1;
            Delay_ms(3000);

            if (set == 0) {
                set = 1;
                sendsms(alert);
                Delay_ms(1000);
                buzz = 0;
            }
        } else {
            Lcd_COut(1, 1, "   SMART CROP   ");
            Lcd_COut(2, 1, "   PROTECTION   ");
            Delay_ms(600);
            set = 0;
            Delay_ms(600);
        }
    }
}
