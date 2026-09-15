/****************************************************************************
 * CARMEN Master - read Cont. Meas Frames and read register 0x33
 ****************************************************************************/

//-----------------------------------------------------------------------------
//  CCU Configuration
//-----------------------------------------------------------------------------
#define CCU_CONTROL (UA_CCU_EN_UA_DIV_512 | UA_CCU_SERIAL_OUT_57_6k | UA_CCU_CLK_IN_14_7_MHz | UA_CCU_I2C_DIV_1024 | UA_CCU_AN_SWITCH_ENABLE | UA_CCU_AN_SWITCH_VAL(100) | UA_CCU_IF_CDI_ENABLE | UA_CCU_SMEM_ENABLE | UA_CCU_HMEM_ENABLE | UA_CCU_EL_TEMP_ENABLE | UA_CCU_FREQU_MEAS_ENABLE | UA_CCU_ENP_ENABLE | UA_CCU_HISTOROM_APPDATA1_ENABLE | UA_CCU_HISTOROM_APPDATA2_ENABLE | UA_CCU_PIEZO_CAP_REF_GPIO7 | UA_CCU_PWM_MEAS_DISABLE | UA_CCU_CARMEN_AUTO_FRAME_TRIG | UA_CCU_UART_NOT_INVERTED)
#define CCU_CONTROL2 (UA_CCU2_UART_STANDARD | UA_CCU2_SENS_EEP_INT | UA_CCU2_TMP100_1MIN | UA_CCU2_AN_SWITCH_DIV_16 | UA_CCU2_PIEZO_CAP_REF_GPIO7 | UA_CCU2_AN_SWITCH_REF_GPIO7 | UA_CCU2_APPDATA1_CRC_ENABLE | UA_CCU2_APPDATA2_CRC_ENABLE | UA_CCU2_APPDATA3_CRC_DISABLE)

//-----------------------------------------------------------------------------
//  Firmware & Core Check
//-----------------------------------------------------------------------------
#define FIRMWARE_REV (10000)
#define ENP_FIRMWARE_REV_MSB (0x302E3130)
#define ENP_FIRMWARE_REV_LSB (0x30302E30)
#define CORE_CHECK_CONFIG (CORE_CHECK_ENABLE | CORE_CHECK_CRC6(0x2A) | CORE_CHECK_TIME_LOW_LIMIT(247) | CORE_CHECK_TIME_HIGH_LIMIT(26))

//-----------------------------------------------------------------------------
//  ADC Configuration
//-----------------------------------------------------------------------------
#define ADC_CONVERSION_CONF (UA_ADC_ENABLE | UA_ADC_CHS_VINP1)
#define ADC_CONVERSION_TIME (UA_ADC_DELAY_LSB(0) | UA_ADC_CONV_TIME(100))

//-----------------------------------------------------------------------------
//  GPIO Configuration
//-----------------------------------------------------------------------------
#define GPIO_DIRECTION 	(0x0000FFB4)
#define GPIO_FUNCTION 	(0x0FFF003C)
#define CLK_IN_HZ 29491200

//-----------------------------------------------------------------------------
//  Watchdog
//-----------------------------------------------------------------------------
#define TOGGLE_WATCHDOG     (UA_GPIO_OUT_TOGGLE = 0x0800)

//=============================================================================
//  Includes
//=============================================================================
#include "ua_custom.h"

/* commands */

#define CARMEN_MASTER_CMD_READ_STATUS (UA_CARMEN_MASTER_CMD_BYTE(0x05))
#define CARMEN_MASTER_CMD_STOP_DSP (UA_CARMEN_MASTER_CMD_BYTE(0xA0))
#define CARMEN_MASTER_CMD_CONT_DSP (UA_CARMEN_MASTER_CMD_BYTE(0xA1))
#define CARMEN_MASTER_CMD_RD_REG (UA_CARMEN_MASTER_CMD_BYTE(0x33) | UA_CARMEN_MASTER_ADDR1(0x02) | UA_CARMEN_MASTER_ADDR0(0x20) | UA_CARMEN_MASTER_BL(0x01))
#define CARMEN_MASTER_CMD_RD_MEAS (UA_CARMEN_MASTER_CMD_BYTE(0x35) | UA_CARMEN_MASTER_ADDR1(0x02) | UA_CARMEN_MASTER_ADDR0(0x20) | UA_CARMEN_MASTER_BL(0x01))
#define CARMEN_MASTER_CMD_WD_EEP (UA_CARMEN_MASTER_CMD_BYTE(0x02) | UA_CARMEN_MASTER_ADDR1(0x01) | UA_CARMEN_MASTER_ADDR0(0xA0) | UA_CARMEN_MASTER_BL(0x01))
#define CARMEN_MASTER_CMD_WD_REG (UA_CARMEN_MASTER_CMD_BYTE(0x32) | UA_CARMEN_MASTER_ADDR1(0x02) | UA_CARMEN_MASTER_ADDR0(0x20) | UA_CARMEN_MASTER_BL(0x01))
#define CARMEN_MASTER_CMD_WR_RATE (UA_CARMEN_MASTER_CMD_BYTE(0x32) | UA_CARMEN_MASTER_ADDR1(0x02) | UA_CARMEN_MASTER_ADDR0(0x21) | UA_CARMEN_MASTER_BL(0x01))

// Read each relevant typeplate DWord separately. The response header occupies
// CARMEN_RW_Buffer[0], so BL=1 keeps header and one data DWord unambiguous.
#define CARMEN_MASTER_CMD_RD_TYPEPLATE_190 (UA_CARMEN_MASTER_CMD_BYTE(0x03) | UA_CARMEN_MASTER_ADDR1(0x01) | UA_CARMEN_MASTER_ADDR0(0x90) | UA_CARMEN_MASTER_BL(0x01))
#define CARMEN_MASTER_CMD_RD_TYPEPLATE_191 (UA_CARMEN_MASTER_CMD_BYTE(0x03) | UA_CARMEN_MASTER_ADDR1(0x01) | UA_CARMEN_MASTER_ADDR0(0x91) | UA_CARMEN_MASTER_BL(0x01))
#define CARMEN_MASTER_CMD_RD_TYPEPLATE_192 (UA_CARMEN_MASTER_CMD_BYTE(0x03) | UA_CARMEN_MASTER_ADDR1(0x01) | UA_CARMEN_MASTER_ADDR0(0x92) | UA_CARMEN_MASTER_BL(0x01))
#define CARMEN_MASTER_CMD_RD_TYPEPLATE_193 (UA_CARMEN_MASTER_CMD_BYTE(0x03) | UA_CARMEN_MASTER_ADDR1(0x01) | UA_CARMEN_MASTER_ADDR0(0x93) | UA_CARMEN_MASTER_BL(0x01))
#define CARMEN_MASTER_CMD_RD_TYPEPLATE_194 (UA_CARMEN_MASTER_CMD_BYTE(0x03) | UA_CARMEN_MASTER_ADDR1(0x01) | UA_CARMEN_MASTER_ADDR0(0x94) | UA_CARMEN_MASTER_BL(0x01))

#define CARMEN_MASTER_POINTER_TEST (UA_CARMEN_MASTER_RW_PTR(0x100) | UA_CARMEN_MASTER_MEAS_PTR(0x110))
#define CARMEN_MASTER_POINTER_TEST_SEND (UA_CARMEN_MASTER_RW_PTR(0x101) | UA_CARMEN_MASTER_MEAS_PTR(0x110))
#define CARMEN_MASTER_CONFIG_TEST (UA_CARMEN_MASTER_PHY_SPI | UA_CARMEN_MASTER_SPI_SPEED_461k | UA_CARMEN_MASTER_ENABLE)
#define CARMEN
//#define CARMEN_MASTER_CONFIG_TEST (UA_CARMEN_MASTER_PHY_SPI | UA_CARMEN_MASTER_SPI_SPEED_922k | UA_CARMEN_MASTER_ENABLE)
//#define CARMEN_MASTER_CONFIG_TEST (UA_CARMEN_MASTER_PHY_SPI | UA_CARMEN_MASTER_SPI_SPEED_3_686M | UA_CARMEN_MASTER_ENABLE)

//-----------------------------------------------------------------------------
//  Transmit pause cycles
//-----------------------------------------------------------------------------
#define CARMEN_MASTER_TX_PAUSE_CYCLES   10

//-----------------------------------------------------------------------------
//  WCARMEN rate register (0x0221): adc_rate=5ms, adc_clk=102.4kHz, dsp_rate=10ms, digout_rate=10ms (table rate register)
//-----------------------------------------------------------------------------
#define CARMEN_RATE_REG_VALUE 0x00020342

//-----------------------------------------------------------------------------
//  Bestaetigte Speicherzuordnung (ACF) und Protokoll-Byte-Tabellen
//  (S&C CARMEN Customer Manual Rev. H, 420015456, Kap. 5 / 7.2 / 7.3 / 7.1.1)
//-----------------------------------------------------------------------------
// 1) Master-Buffer-Belegung (DMEM), aus dem ACF abgeleitet:
//      ".data", 0x100, 0x4, ".bss.CARMEN_RW_Buffer"    -> CARMEN_RW_Buffer[0..3]   @ 0x100-0x103
//      ".data", 0x110, 0x6, ".bss.CARMEN_Meas_Buffer"  -> CARMEN_Meas_Buffer[0..5] @ 0x110-0x115
//    UA_CARMEN_MASTER_POINTER = RW_PTR(0x100) | MEAS_PTR(0x110) (CARMEN_MASTER_POINTER_TEST)
//    passt exakt zu dieser Zuordnung.
//
// 2) CARMEN EEPROM-Read-Antwort (Kommando 0x03, BL=1), Kap. 7.3:
//      Byte-Strom: CMD, STAT2, BL, DATA0, DATA1, DATA2, DATA3, CRC0, CRC1 (9 Byte)
//    Der UA_CARMEN_MASTER trennt Protokoll-Rahmen und Nutzdaten selbststaendig:
//      CARMEN_RW_Buffer[0] = Antwort-/Statuswort (CMD/STAT2/BL-Echo), kein Nutzdatum
//      CARMEN_RW_Buffer[1] = reines Daten-DWord (DATA0..DATA3), identisch zum
//                             EEPROM-DWord an der angefragten Adresse
//      CARMEN_RW_Buffer[2..3] = fuer BL=1 nicht neu beschrieben (Reste vom letzten Transfer)
//    Gegenpruefung: Kap. 5 verlangt fuer LRV_x/URV_x "obere 3 Byte = short-IEEE-Float,
//    Byte0 mit 0 auffuellen, um ein Standard-IEEE754-Float zu erhalten" - genau das
//    liefert (CARMEN_RW_Buffer[1] & 0xFFFFFF00) unter obiger Annahme. Zusaetzlich zur
//    Laufzeit ueber dbg_typeplate_valid abgesichert (Typeplate Type an 0x190 muss
//    laut Kap. 5 immer 0x04 sein).
//
// 3) Byte-Layout innerhalb eines EEPROM-DWords (DATA0 = DATA[7:0] = Byte0 = LSB,
//    DATA3 = DATA[31:24] = Byte3 = MSB, Kap. 7.3):
//      0x190: Byte0=Typeplate Type (0x04)             Byte1..3=ULID[0..2]
//      0x191: Byte0..3=ULID[3..6]
//      0x192: Byte0..3=ULID[7..10]
//      0x193: Byte0=MT_1 (Messgroessen-Code DigOut1)   Byte1..3=LRV_1 (short IEEE)
//      0x194: Byte0=ST_1(Bit7..4)/PT_1(Bit3..0)         Byte1..3=URV_1 (short IEEE)
//    ULID[0..10] ergibt in dieser Reihenfolge die 11-Byte-Seriennummer (Kap. 5,
//    "Serial number Mike II"). "short IEEE" = obere 3 Byte eines IEEE754-Float,
//    Byte0 mit 0 aufgefuellt.
//
// 4) Measurement Frame1 (Kommando 0x35, Kap. 7.1.1 / 7.2): CMD, DigOut1_0..2 (24bit),
//    DigOut2_0..1 (16bit), DigOut3_0..1 (16bit), STAT0..2 (24bit), CRC0..1 - 13 Byte
//    gesamt. Dieser Frame enthaelt KEIN viertes DigOut - digout4/digout4_fixed unten
//    sind daher kein protokolldefinierter Messwert, sondern nur zu Diagnosezwecken
//    mitgefuehrt.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Debug registers
//-----------------------------------------------------------------------------
volatile ua_word_t dbg_config_rb                = 0;
volatile ua_word_t dbg_cmd_rb                   = 0;
volatile ua_word_t dbg_ptr_rb                   = 0;
volatile ua_word_t dbg_error_rb                 = 0;
volatile ua_word_t dbg_error_rb1                = 0;
volatile ua_word_t dbg_error_rb_stat            = 0;
volatile ua_word_t dbg_error_rb_wd_eep          = 0;
volatile ua_word_t dbg_error_rb_Stop_dsp        = 0;
volatile ua_word_t dbg_error_rb_rate            = 0;
volatile ua_word_t dbg_error_rb_start_dsp       = 0;
volatile ua_word_t dbg_error_rb_typeplate       = 0;
volatile ua_word_t dbg_error_rb_typeplate_head  = 0;

//-----------------------------------------------------------------------------
//  Typeplate (Typenschild) registers
//-----------------------------------------------------------------------------
// Typenschild (Kapitel 5): DigOut1-Messgröße und Messbereich, einmalig beim Start gelesen
volatile ua_word_t MT_1  = 0;
volatile ua_word_t ST_PT = 0;
volatile ua_word_t ST_1  = 0;
volatile ua_word_t PT_1  = 0;
volatile ua_float_t LRV_1 = 0;
volatile ua_float_t URV_1 = 0;

// ULID / Seriennummer (11 Byte, Kap. 5), zusammengesetzt aus 0x190 Byte1-3,
// 0x191 Byte0-3 und 0x192 Byte0-3 in aufsteigender Byte-Reihenfolge (ULID[0]..ULID[10]).
volatile ua_word_t ULID[11] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// 1, wenn alle fuenf Typeplate-Einzeltransfers (0x190-0x194) fehlerfrei waren UND
// der Typeplate Type an 0x190 den erwarteten Wert 0x04 hat. Nur dann sind
// MT_1/ST_1/PT_1/LRV_1/URV_1/ULID gueltig und die Buffer-Byte-Zuordnung ist fuer
// diesen Zyklus empirisch bestaetigt.
volatile ua_word_t dbg_typeplate_valid = 0;

//-----------------------------------------------------------------------------
//  Debug Typeplate (Typenschild) registers
//-----------------------------------------------------------------------------
// Diagnose: rohe Worte 0x190-0x193 zum Gegenchecken der Adressierung (0x190 muss 0x04 sein)
volatile ua_word_t dbg_typeplate_type = 0;
volatile ua_word_t dbg_serial_word1   = 0;
volatile ua_word_t dbg_serial_word2   = 0;
volatile ua_word_t dbg_word_0193_raw  = 0;
volatile ua_word_t dbg_word_0194_raw  = 0;
volatile ua_word_t dbg_typeplate_header = 0;
volatile ua_word_t dbg_typeplate_194_error = 0;
volatile ua_word_t dbg_word_0190_raw = 0;
volatile ua_word_t dbg_word_0191_raw = 0;
volatile ua_word_t dbg_word_0192_raw = 0;
volatile ua_word_t dbg_typeplate_190_error = 0;
volatile ua_word_t dbg_typeplate_191_error = 0;
volatile ua_word_t dbg_typeplate_192_error = 0;
volatile ua_word_t dbg_typeplate_193_error = 0;

volatile ua_word_t dbg_stat0   = 0;
volatile ua_word_t dbg_stat1   = 0;
volatile ua_word_t dbg_stat2   = 0;

volatile ua_word_t rb_stop_dsp_word = 0;
volatile ua_word_t rb_WD_EEP_word = 0;
volatile ua_word_t rb_start_dsp_word = 0;
volatile ua_word_t rb_stat_word = 0;

volatile ua_word_t digout1 = 0;
volatile ua_word_t digout2 = 0;
volatile ua_word_t digout3 = 0;
volatile ua_word_t digout4 = 0;

volatile ua_word_t stat0   = 0;
volatile ua_word_t stat1   = 0;
volatile ua_word_t stat2   = 0;

volatile ua_int_t dbg_requests = 0;
volatile ua_int_t dbg_responses = 0;
volatile ua_int_t dbg_errors = 0;

volatile ua_float_t dbg_pressure = 0;
volatile ua_float_t dbg_temperature = 0;
volatile ua_float_t digout1_fixed = 0;
volatile ua_float_t digout2_fixed = 0;
volatile ua_float_t digout3_fixed = 0;
volatile ua_float_t digout4_fixed = 0;

// Diagnose-Snapshot des kompletten RW-Buffers UNMITTELBAR VOR dem einzelnen
// BL=1-Read von 0x0193 (enthaelt damit die Reste des vorangegangenen 0x0192-Reads).
volatile ua_word_t dbg_carmen_buffer_pre_0 = 0;
volatile ua_word_t dbg_carmen_buffer_pre_1 = 0;
volatile ua_word_t dbg_carmen_buffer_pre_2 = 0;
volatile ua_word_t dbg_carmen_buffer_pre_3 = 0;

// Diagnose-Snapshot des kompletten RW-Buffers UNMITTELBAR NACH demselben Read.
volatile ua_word_t dbg_carmen_buffer_0 = 0;
volatile ua_word_t dbg_carmen_buffer_1 = 0;
volatile ua_word_t dbg_carmen_buffer_2 = 0;
volatile ua_word_t dbg_carmen_buffer_3 = 0;

volatile ua_int_t pause_ctr = CARMEN_MASTER_TX_PAUSE_CYCLES;

//-----------------------------------------------------------------------------
//  CARMEN buffers
//-----------------------------------------------------------------------------
volatile ua_word_t CARMEN_RW_Buffer[4] = {0, 0, 0, 0};
volatile ua_word_t CARMEN_Meas_Buffer[6] = {0, 0, 0, 0, 0, 0};

ua_float_t Fixed24ToFloat(ua_word_t value)
{
    value &= 0x00FFFFFFu;

    if(value & 0x00800000u)
    {
        return -((ua_float_t)((~value + 1u) & 0x00FFFFFFu) / 16777216.0f);
    }

    return (ua_float_t)value / 16777216.0f;
}

ua_float_t Fixed16ToFloat(ua_word_t value)
{
    value &= 0x0000FFFFu;

    if(value & 0x00008000u)
    {
        return -((ua_float_t)((~value + 1u) & 0x0000FFFFu) / 65536.0f);
    }

    return (ua_float_t)value / 65536.0f;
}

// ------------------------
// -- Eine Pause in UA-Zyklen ausführen --
// ------------------------
void PauseCycles(ua_int_t cycles)
{
    volatile ua_int_t counter = cycles;

    while(counter > 0)
    {
        counter--;
    }
}

// ------------------------
// -- Einen CARMEN-Transfer ausführen --
// -- Kommando schreiben -- Transfer starten -- Pause -- auf BUSY warten --
// -- Rückgabewert: Fehlerstatus des Transfers
// ------------------------
ua_word_t CarmenMasterTransfer(ua_word_t command, ua_int_t pause_cycles)
{
    UA_CARMEN_MASTER_CMD = command;
    UA_CARMEN_MASTER_CONFIG_SET = UA_CARMEN_MASTER_START;

    UA_SLEEP;

    if(pause_cycles > 0)
    {
        PauseCycles(pause_cycles);
    }

    while(UA_CARMEN_MASTER_BUSY_READBACK)
    {
        UA_SLEEP;
    }

    return UA_CARMEN_MASTER_ERROR_READBACK;
}

void ua_main()
{
    dbg_error_rb1  = UA_CARMEN_MASTER_ERROR_READBACK;

    pause_ctr = 50000;
    PauseCycles(pause_ctr);

    UA_CARMEN_MASTER_CONFIG  = CARMEN_MASTER_CONFIG_TEST;
    UA_CARMEN_MASTER_POINTER = CARMEN_MASTER_POINTER_TEST;

    // ------------------------
    // -- Status lesen --
    // -- CARMEN_MASTER_CMD_READ_STATUS = 0x05
    // ------------------------
    dbg_error_rb_stat = CarmenMasterTransfer(CARMEN_MASTER_CMD_READ_STATUS, 0);

    UA_SLEEP;
    rb_stat_word = CARMEN_RW_Buffer[1];
    UA_SLEEP;

    // ------------------------
    // -- DSP stoppen --
    // -- CARMEN_MASTER_CMD_STOP_DSP = 0xA0
    // ------------------------
    dbg_error_rb_Stop_dsp = CarmenMasterTransfer(CARMEN_MASTER_CMD_STOP_DSP, 0);
    rb_stop_dsp_word = CARMEN_RW_Buffer[0];
    UA_SLEEP;

    // ------------------------
    // -- Typenschild lesen (0x0190-0x0194, je ein BL=1-Read, DSP muss gestoppt sein) --
    // -- Buffer-/Byte-Zuordnung siehe Tabellen im Dateikopf. Jeder Read wird einzeln --
    // -- mit Fehlerstatus erfasst, die Felder werden erst nach Erfolgspruefung --
    // -- (dbg_typeplate_valid) interpretiert. --
    // ------------------------
    dbg_error_rb_typeplate_head = CarmenMasterTransfer(CARMEN_MASTER_CMD_RD_TYPEPLATE_190, 0);
    dbg_typeplate_header    = CARMEN_RW_Buffer[0];
    dbg_word_0190_raw       = CARMEN_RW_Buffer[1];
    dbg_typeplate_190_error = dbg_error_rb_typeplate_head;
    dbg_typeplate_type      = dbg_word_0190_raw & 0xFFu;   // Byte 0 (LSB): Typeplate Type, muss 0x04 sein

    dbg_typeplate_191_error = CarmenMasterTransfer(CARMEN_MASTER_CMD_RD_TYPEPLATE_191, 0);
    dbg_word_0191_raw = CARMEN_RW_Buffer[1];
    dbg_serial_word1  = dbg_word_0191_raw;

    dbg_typeplate_192_error = CarmenMasterTransfer(CARMEN_MASTER_CMD_RD_TYPEPLATE_192, 0);
    dbg_word_0192_raw = CARMEN_RW_Buffer[1];
    dbg_serial_word2  = dbg_word_0192_raw;

    // Snapshot des gesamten RW-Buffers unmittelbar VOR dem 0x0193-Read (Reste von 0x0192)
    dbg_carmen_buffer_pre_0 = CARMEN_RW_Buffer[0];
    dbg_carmen_buffer_pre_1 = CARMEN_RW_Buffer[1];
    dbg_carmen_buffer_pre_2 = CARMEN_RW_Buffer[2];
    dbg_carmen_buffer_pre_3 = CARMEN_RW_Buffer[3];

    dbg_error_rb_typeplate  = CarmenMasterTransfer(CARMEN_MASTER_CMD_RD_TYPEPLATE_193, 0);
    dbg_typeplate_193_error = dbg_error_rb_typeplate;
    dbg_word_0193_raw       = CARMEN_RW_Buffer[1];

    // Snapshot des gesamten RW-Buffers unmittelbar NACH dem 0x0193-Read
    dbg_carmen_buffer_0 = CARMEN_RW_Buffer[0];
    dbg_carmen_buffer_1 = CARMEN_RW_Buffer[1];
    dbg_carmen_buffer_2 = CARMEN_RW_Buffer[2];
    dbg_carmen_buffer_3 = CARMEN_RW_Buffer[3];

    dbg_typeplate_194_error = CarmenMasterTransfer(CARMEN_MASTER_CMD_RD_TYPEPLATE_194, 0);
    dbg_word_0194_raw = CARMEN_RW_Buffer[1];

    UA_SLEEP;

    // Buffer-Byte-Zuordnung fuer diesen Zyklus nur dann als bestaetigt behandeln, wenn
    // alle fuenf Einzeltransfers fehlerfrei waren UND der Typeplate Type == 0x04 ist.
    dbg_typeplate_valid = ((dbg_typeplate_type == 0x04u) &&
                            (dbg_typeplate_190_error == 0u) &&
                            (dbg_typeplate_191_error == 0u) &&
                            (dbg_typeplate_192_error == 0u) &&
                            (dbg_typeplate_193_error == 0u) &&
                            (dbg_typeplate_194_error == 0u)) ? 1u : 0u;

    if(dbg_typeplate_valid)
    {
        // Byte 0 (LSB) der jeweiligen DWords ist bereits vom Nutzwert belegt (MT_1 bzw.
        // ST_PT); fuer LRV_1/URV_1 bleiben nur die oberen 3 Byte (short IEEE), Byte0 = 0.
        ua_word_t lrv1_bits = dbg_word_0193_raw & 0xFFFFFF00u;
        ua_word_t urv1_bits = dbg_word_0194_raw & 0xFFFFFF00u;

        // ULID/Seriennummer (11 Byte, Kap. 5): 0x190 Byte1-3, 0x191 Byte0-3, 0x192 Byte0-3
        ULID[0] = (dbg_word_0190_raw >>  8) & 0xFFu;
        ULID[1] = (dbg_word_0190_raw >> 16) & 0xFFu;
        ULID[2] = (dbg_word_0190_raw >> 24) & 0xFFu;
        ULID[3] =  dbg_word_0191_raw        & 0xFFu;
        ULID[4] = (dbg_word_0191_raw >>  8) & 0xFFu;
        ULID[5] = (dbg_word_0191_raw >> 16) & 0xFFu;
        ULID[6] = (dbg_word_0191_raw >> 24) & 0xFFu;
        ULID[7] =  dbg_word_0192_raw        & 0xFFu;
        ULID[8] = (dbg_word_0192_raw >>  8) & 0xFFu;
        ULID[9] = (dbg_word_0192_raw >> 16) & 0xFFu;
        ULID[10] = (dbg_word_0192_raw >> 24) & 0xFFu;

        MT_1  = dbg_word_0193_raw & 0xFFu;            // Byte 0: Messgrößen-Code
        ST_PT = dbg_word_0194_raw & 0xFFu;            // Byte 0: Sensor-/Pressure-Type
        ST_1  = (ST_PT >> 4) & 0x0Fu;                 // Bits 7..4: Sensor Type
        PT_1  = ST_PT & 0x0Fu;                        // Bits 3..0: Pressure Measurement Type
        LRV_1 = *(ua_float_t*)&lrv1_bits;             // Bits reinterpretieren, kein Werte-Cast
        URV_1 = *(ua_float_t*)&urv1_bits;
    }

    UA_SLEEP;

    // ------------------------
    // -- Betriebsart setzen --
    // -- 0x00033061 = Single-Shot-Modus
    // -- 0x00033071 = Continuous-Modus
    // ------------------------
    CARMEN_RW_Buffer[0] = 0x00033061;

    dbg_error_rb_wd_eep = CarmenMasterTransfer(CARMEN_MASTER_CMD_WD_REG, 0);
    rb_WD_EEP_word = CARMEN_RW_Buffer[0];
    UA_SLEEP;

    // ------------------------
    // -- Messrate setzen (rate-Register auf CARMEN-Adresse 0x0221) --
    // -- steuert adc_rate/dsp_rate und damit die Round-Trip-Zeit jeder Einzelmessung --
    // ------------------------
    CARMEN_RW_Buffer[0] = CARMEN_RATE_REG_VALUE;
    dbg_error_rb_rate = CarmenMasterTransfer(CARMEN_MASTER_CMD_WR_RATE, 0);

    // ------------------------
    // -- DSP starten --
    // -- CARMEN_MASTER_CMD_CONT_DSP = 0xA1
    // ------------------------
    dbg_error_rb_start_dsp = CarmenMasterTransfer(CARMEN_MASTER_CMD_CONT_DSP, 0);
    rb_start_dsp_word = CARMEN_RW_Buffer[0];

    dbg_config_rb = UA_CARMEN_MASTER_CONFIG_READ;
    dbg_cmd_rb = UA_CARMEN_MASTER_CMD_READ;
    dbg_ptr_rb = UA_CARMEN_MASTER_POINTER_READ;


    while(1)
    {
        dbg_requests++;

        pause_ctr = CARMEN_MASTER_TX_PAUSE_CYCLES;
        dbg_error_rb = CarmenMasterTransfer(CARMEN_MASTER_CMD_RD_MEAS, pause_ctr);

		if(dbg_error_rb)
        {
            dbg_errors++;
        }
        else
        {
            dbg_responses++;
        }

        ua_word_t stat_word = CARMEN_Meas_Buffer[1];
		stat0 =  stat_word        & 0xFFu;
		stat1 = (stat_word >>  8) & 0xFFu;
		stat2 = (stat_word >> 16) & 0xFFu;

        digout1 =  CARMEN_Meas_Buffer[2];
        digout2 =  CARMEN_Meas_Buffer[3];
        digout3 =  CARMEN_Meas_Buffer[4];
        // Hinweis (Kap. 7.1.1/7.2): Measurement Frame1 (Kommando 0x35) ueberträgt nur
        // DigOut1..DigOut3 + STAT + CRC. Ein viertes DigOut ist in diesem Frame nicht
        // definiert; CARMEN_Meas_Buffer[5]/digout4 werden nur zu Diagnosezwecken weiter
        // ausgewertet und sind KEIN gueltiger Messwert.
        digout4 =  CARMEN_Meas_Buffer[5];

        digout1_fixed = Fixed24ToFloat(digout1);
        digout2_fixed = Fixed16ToFloat(digout2);
        digout3_fixed = Fixed16ToFloat(digout3);
        digout4_fixed = Fixed16ToFloat(digout4);

        if((MT_1 >= 1u) && (MT_1 <= 11u))
        {
            // Skalierung nach Kap. 4.5: Pdigi = P / (4 * Pnominal), Pnominal =
            // max(|LRV_1|, |URV_1|) -> P = Pdigi * 4 * Pnominal. Bestaetigt gegen das
            // Beispiel in Kap. 4.5 (PLRV=-1bar, PURV=2bar -> Pdigimin=-0.125, Pdigimax=0.25).
            ua_float_t pressure_nominal = (LRV_1 < 0.0f ? -LRV_1 : LRV_1);
            ua_float_t urv_abs = (URV_1 < 0.0f ? -URV_1 : URV_1);

            if(urv_abs > pressure_nominal)
            {
                pressure_nominal = urv_abs;
            }

            dbg_pressure = (pressure_nominal / 0.25f) * digout1_fixed;
        }

        // DigOut2/DigOut3 sind hier bewusst nur als normierte Fixed-Point-Werte
        // (Bereich -0.5 .. +0.5-1LSB, Kap. 4.1) verfuegbar: die zugehörigen Messbereiche
        // LRV_2/URV_2 (0x195/0x196) bzw. LRV_3/URV_3 (0x197/0x198) liegen außerhalb des
        // in diesem Modul gelesenen Typeplate-Bereichs (0x190-0x194) und muessten fuer
        // eine vollständige Skalierung in Engineering Units zusätzlich eingelesen werden.

        TOGGLE_WATCHDOG;
    }
}
