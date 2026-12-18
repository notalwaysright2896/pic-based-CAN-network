/*
 * Arduino CAN monitor bridge.
 * UART record: A5 | ID_LO | ID_HI | DLC | DATA[0..DLC-1] | XOR checksum.
 * Serial1: PIC gateway (~9615 baud); Serial: PC (4800 baud legacy output).
 */
static const uint8_t SYNC_BYTE = 0xA5;
static uint8_t record[13];
static uint8_t used = 0u;
static uint8_t expected = 0u;
static unsigned long lastByteMs = 0u;

static void printCanRecord(const uint8_t *b)
{
    uint16_t id = (uint16_t)b[1] | ((uint16_t)(b[2] & 0x07u) << 8);
    uint8_t dlc = b[3], i;
    Serial.print("ID=0x");
    Serial.print(id, HEX);
    Serial.print(" DLC=");
    Serial.print(dlc);
    Serial.print(" DATA=");
    for (i = 0u; i < dlc; ++i) {
        if (i) Serial.print(' ');
        if (b[4u + i] < 0x10u) Serial.print('0');
        Serial.print(b[4u + i], HEX);
    }
    Serial.println();
}

void setup()
{
    Serial.begin(115200);
    Serial1.begin(9600);
}

void loop()
{
    if (used != 0u && (millis() - lastByteMs) > 100u) {
        used = 0u;
        expected = 0u;
    }

    while (Serial1.available() > 0) {
        uint8_t value = (uint8_t)Serial1.read();
        lastByteMs = millis();

        if (used == 0u) {
            if (value == SYNC_BYTE) {
                record[used++] = value;
            }
            continue;
        }

        if (used < sizeof(record)) record[used++] = value;
        if (used == 4u) {
            if (record[3] > 8u) {
                used = 0u;
                expected = 0u;
                Serial.println("UART frame rejected: invalid DLC");
                continue;
            }
            expected = (uint8_t)(5u + record[3]);
        }
        if (expected != 0u && used == expected) {
            uint8_t i, checksum = 0u;
            for (i = 1u; i < (uint8_t)(expected - 1u); ++i)
                checksum ^= record[i];
            if (checksum == record[expected - 1u]) printCanRecord(record);
            else Serial.println("UART frame rejected: checksum");
            used = 0u;
            expected = 0u;
        }
    }
}
