#pragma once

#include <Wire.h>
#include <Enes100.h>

/*
 * File AI Disclosure:
 * - Converted flame sensor code from repo (below) into static fields & functions
 * - Generated the getCandlesLit and printData functions
 * Repo (MIT License):
 * https://github.com/omron-devhub/d6t-2jcieev01-arduino/blob/master/examples/d6t-44l/d6t-44l.ino
 */

class FlameSensor {
private:
    static constexpr uint8_t D6T_ADDR = 0x0A;  // I2C 7-bit address
    static constexpr uint8_t D6T_CMD = 0x4C;   // D6T command register
    static constexpr uint8_t N_ROW = 4;
    static constexpr uint8_t N_PIXEL = 16;
    static constexpr uint8_t N_READ = 35;

    inline static uint8_t rbuf[N_READ];
    inline static double pix_data[N_PIXEL];

    // Helper functions for CRC and byte conversion
    static uint8_t calc_crc(uint8_t data) {
        int index;
        uint8_t temp;
        for (index = 0; index < 8; index++) {
            temp = data;
            data <<= 1;
            if (temp & 0x80) {data ^= 0x07;}
        }
        return data;
    }
    /*
     * Packet Error Check (PEC) calculation.
     */
    static bool D6T_checkPEC(uint8_t buf[], int n) {
        int i;
        uint8_t crc = calc_crc((D6T_ADDR << 1) | 1);  // I2C Read address (8bit)
        for (i = 0; i < n; i++) {
            crc = calc_crc(buf[i] ^ crc);
        }
        bool ret = crc != buf[n];
        if (ret) {
            Enes100.print("PEC check failed:");
            Enes100.print(crc, HEX);
            Enes100.print("(cal) vs ");
            Enes100.print(buf[n], HEX);
            Enes100.println("(get)");
        }
        return ret;
    }

    /*
     * Convert 16bit byte stream data to int
     */
    static int16_t conv8us_s16_le(uint8_t* buf, int n) {
        uint16_t ret;
        ret = (uint16_t)buf[n];
        ret += ((uint16_t)buf[n + 1]) << 8;
        return (int16_t)ret;   // and convert negative.
    }

    /*
     * Convert temperature data to Celsius
     */
    double convTemp(int16_t raw) {
        return raw * 0.001;
    }

public:
    /*
     * Initialize sensor
     */
    static void initialize() {
        Wire.begin(); // i2c master
        delay(620);   // Startup stabilization delay
    }

    /*
     * Update sensor data
     */
    static void update() {
        int i = 0;
        int16_t itemp = 0;

        // Read data via I2C
        memset(rbuf, 0, N_READ);
        Wire.beginTransmission(D6T_ADDR);
        Wire.write(D6T_CMD);
        Wire.endTransmission();

        delay(1);

        Wire.requestFrom((uint8_t)D6T_ADDR, (uint8_t)N_READ);
        while (Wire.available()) {
            rbuf[i++] = Wire.read();
        }

        // Run packet error check
        D6T_checkPEC(rbuf, N_READ - 1);

        // Convert raw bytes to temperature data (degC)
        for (i = 0; i < N_PIXEL; i++) {
            itemp = conv8us_s16_le(rbuf, 2 + 2 * i);
            pix_data[i] = (double)itemp / 10.0;
        }
    }

    /*
     * Returns the number of candles lit based on the threshold temperature
     */
    static int getCandlesLit(double thresholdTemp) {
        int activeCount = 0;
        for (int i = 0; i < N_PIXEL; i++) {
            if (pix_data[i] >= thresholdTemp) {
                activeCount++;
            }
        }
        return activeCount;
    }

    /*
     * Prints temperature 2d-array
     */
    static void printData() {
        for (int i = 0; i < N_PIXEL; i++) {
            Enes100.print(pix_data[i]);
            Enes100.print("\t");
            if ((i + 1) % 4 == 0) {
                Enes100.println();
            }
        }
        Enes100.println("--------------------");
    }
};
