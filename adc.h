/*
 * adc.h
 *
 *  Created on: 14 Jan 2026
 *      Author: brend
 */
//Device Name: MCP3464RT
#ifndef INC_ADC_H_
#define INC_ADC_H_

#include "stm32f4xx_hal.h"
#include "main.h"
#include <stdlib.h>
extern SPI_HandleTypeDef hspi1;

struct adcReturn{
	ch0;
	ch1;
	ch2;
	ch3;
	ch4;
	ch5;
	ch6;
	ch7;
};
/*
 * =================================================
 * 					Registers
 * =================================================
 */
#define REG_ADCDATA 0x00
#define REG_CONFIG0 0x01
#define REG_CONFIG1 0x02
#define REG_CONFIG2 0x03
#define REG_CONFIG3 0x04
#define REG_IRQ 0x05
#define REG_MUX 0x06
#define REG_SCAN 0x07
#define REG_TIMER 0x08
#define REG_OFFSETCAL 0x09
#define REG_GAINCAL 0x0A
#define REG_LOCK 0x0D
#define REG_CRCCFG 0x0F

/*
 * =================================================
 * 					Fast Commands
 * =================================================
 */
#define CMD_RESET 0x78
#define CMD_CONV_START 0x68
#define CMD_STANDBY 0x6C
#define CMD_SHUTDOWN 0x70
#define CMD_SHUTDOWN_FULL 0x74
#define CMD_RD8(ADDR) ((ADDR) << 2) | 0x41
#define CMD_WR(ADDR) ((ADDR) << 2) | 0x42
#define CMD_RD(ADDR) ((ADDR) << 2) | 0x43

/*
 * =================================================
 * 					   Enums
 * =================================================
 */
//Any missing bits from registers are hardcoded as they are reserved or unused

//CONFIG0 Register - 8-bit
 typedef enum //Bit 7
{
    VREF_SEL_EXT = 0,   //External VREF selected
    VREF_SEL_INT,    //Internal 2.4VREG selected
    IGNORE_VREF_SEL = 6 /* IGNORE - illegal value (largest + 5) */
}VREF_SEL; 

typedef enum //Bit 6
{
    AUXBIT_ = 1,  //Does Nothing
    IGNORE_AUXBIT = 6 /* IGNORE - illegal value (largest + 5) */
}AUXBIT;  

typedef enum //Bit 5:4
{
    CLK_EXT_1 = 0,  //Device clocked externally
    CLK_EXT_2,  //Device clocked externally
    CLK_INT_NPIN,   //Device clocked internally with no output on CLK pin
    CLK_INT_PIN_EN, //Device clocked internally with output on CLK pin
    IGNORE_CLK_SEL = 8 /* IGNORE - illegal value (largest + 5) */
}CLK_SEL;  

typedef enum //Bit 3:2
{
    NC = 0, //No current source is applied 
    _9uA,    //0.9uA current source applied to selected input channel
    _3_7uA,   //3.7uA current source applied to selected input channel
    _15uA,     //15uA current source applied to selected input channel
    IGNORE_CURRENT_SINK_SEL = 8 /* IGNORE - illegal value (largest + 5) */
}CURRENT_SINK_SEL; 

typedef enum //Bit 1:0
{
    SHUTDOWN = 0, //Device is in shutdown mode
    SHUTDOWN_, //Device is in shutdown mode
    STANDBY,    //Device is in standby mode
    CONV,    //Device is in conversion mode 
    IGNORE_ADC_MODE = 8 /* IGNORE - illegal value (largest + 5) */
}ADC_MODE;   

//CONFIG1 Register - 8-bit
typedef enum //Bit 7:6
{
    MCLK = 0, //AMCLK = MCLK
    MCLK_2,  //AMCLK = MCLK/2
    MCLK_4,  //AMCLK = MCLK/4
    MCLK_8,   //AMCLK = MCLK/8
    IGNORE_AMCLK_PRE_SEL = 8 /* IGNORE - illegal value (largest + 5) */
}AMCLK_PRE_SEL;  

typedef enum //Bit 5:2
{
    OSR32 = 0,   //Oversampling Ratio = 32
    OSR64,       //Oversampling Ratio = 64
    OSR128,      //Oversampling Ratio = 128
    OSR256,      //Oversampling Ratio = 256
    OSR512,      //Oversampling Ratio = 512
    OSR1024,     //Oversampling Ratio = 1024
    OSR2048,     //Oversampling Ratio = 2048
    OSR4096,      //Oversampling Ratio = 4096
    OSR8192,      //Oversampling Ratio = 8192
    OSR16384,     //Oversampling Ratio = 16384
    OSR20480,     //Oversampling Ratio = 20480
    OSR24576,     //Oversampling Ratio = 24576
    OSR40960,     //Oversampling Ratio = 40960
    OSR49152,     //Oversampling Ratio = 49152
    OSR81920,     //Oversampling Ratio = 81920
    OSR98304,     //Oversampling Ratio = 98304
    IGNORE_OSR_SEL = 20 /* IGNORE - illegal value (largest + 5) */
}OSR_SEL;  

//CONFIG2 Register - 8-bit
typedef enum //Bit 7:6
{
    BST0_5 = 0, //ADC channel has current 0.5x
    BST0_667, //ADC channel has current 0.66x
    BST1_0, //ADC channel has current 1.0x
    BST2_0,  //ADC channel has current 2.0x
    IGNORE_BST_SEL = 8 /* IGNORE - illegal value (largest + 5) */
}BST_SEL;  

typedef enum //Bit 5:3
{
    G0_33 = 0, //Gain = 0.33
    G1_0,      //Gain = 1
    G2_0,      //Gain = 2
    G4_0,      //Gain = 4
    G8_0,      //Gain = 8
    G16_0,     //Gain = 16
    G32_0,     //Gain = 32 (x16 Ananlog, x2 Digi)
    G64_0,      //Gain = 64 (x16 Ananlog, x4 Digi)
    IGNORE_GAIN_SEL = 12 /* IGNORE - illegal value (largest + 5) */
}GAIN_SEL;  

typedef enum //Bit 2
{
    MUXAZ_0 = 0, //Auto-Zero Disabled
    MUXAZ_1,  //Auto-Zero Enabled
    IGNORE_AZ_MUX = 6 /* IGNORE - illegal value (largest + 5) */
}AZ_MUX;  

typedef enum //Bit 1
{
    REFAZ_0 = 0, //Auto-Zero Disabled
    REFAZ_1,  //Auto-Zero Enabled
    IGNORE_AZ_REF = 6 /* IGNORE - illegal value (largest + 5) */
}AZ_REF;  

//CONFIG3 Register - 8-bit
typedef enum //Bit 7:6
{
    ONESHOT_SHUTDOWN = 0, //One-Shot Shutdown Mode
    ONESHOT_SHUTDOWN_ = 0, //One-Shot Shutdown Mode
    ONESHOT_STANDBY,      //One-Shot Standby Mode
    CONTINUOUS_SCAN,      //Continuous Conversion Mode
    IGNORE_CONV_MODE = 7 /* IGNORE - illegal value (largest + 5) */
}CONV_MODE;  

typedef enum //Bit 5:4
{
    SIMPLE_16 = 0, //16-Bit simple 
    SIMPLE_32,      //32-bit - 16-bit ADC data + 0x0000
    ADV_1,       //32-bit - 8-bit SGN + 16-bit ADC
    ADV_2,        //32-bit - 3-bit CH_ID + 12-bit SGN + 16-bit ADC
    IGNORE_DATA_FORMAT = 8 /* IGNORE - illegal value (largest + 5) */
}DATA_FORMAT;  

typedef enum //Bit 3
{
    CRC_32 = 0, //32-bit CRC
    CRC_16,      //16-bit CRC
    IGNORE_CRC_FORMAT = 6 /* IGNORE - illegal value (largest + 5) */
}CRC_FORMAT;  

typedef enum //Bit 2
{
    CRC_EN_0 = 0, //CRC Disabled
    CRC_EN_1,      //CRC Enabled
    IGNORE_EN_CRCCOM = 6 /* IGNORE - illegal value (largest + 5) */
}EN_CRCCOM;  

typedef enum //Bit 1
{
    OFFCAL_DIS = 0, //Digital offset calib disabled
    OFFCAN_EN,        //Digital offset calib enabled
    IGNORE_EN_OFFCAL = 6 /* IGNORE - illegal value (largest + 5) */
}EN_OFFCAL;  

typedef enum //Bit 0
{
    GAINCAL_DIS = 0, //Digital gain calib disabled
    GAINCAN_EN,        //Digital gain calib enabled
    IGNORE_EN_GAINCAL = 6 /* IGNORE - illegal value (largest + 5) */
}EN_GAINCAL;  

//IRQ Register - 8-bit
typedef enum //Bit 3
{
    IRQ_EN = 0, //IRQ mode enables
    MDAT_EN,      //Data ready mode enabled
    IGNORE_IRQ_MODE1 = 6 /* IGNORE - illegal value (largest + 5) */
}IRQ_MODE1;  

typedef enum //Bit 2
{
    HIGH_Z = 0, //IRQ pin is high impedance (requires pull-up resistor)
    LOGIC_HI,      //IRQ pin is logic high (no pull-up resistor needed)
    IGNORE_IRQ_MODE0 = 6 /* IGNORE - illegal value (largest + 5) */
}IRQ_MODE0;  

typedef enum //Bit 1
{
    FASTCMD_DIS = 0, //Fast commands disabled
    FASTCMD_EN,        //Fast commands enabled
    IGNORE_EN_FASTCMD = 6 /* IGNORE - illegal value (largest + 5) */
}EN_FASTCMD;  

typedef enum //Bit 0
{
    STP_DIS = 0, //Conversion start interrupt outout disabled
    STP_EN,        //Conversion start interrupt output enabled
    IGNORE_EN_STP = 6 /* IGNORE - illegal value (largest + 5) */
}EN_STP;  

//MUX Register - 8-bit
typedef enum //Bit 7:4
{
    PCH0 = 0b0000,
    PCH1 = 0b0001,
    PCH2 = 0b0010,
    PCH3 = 0b0011,
    PCH4 = 0b0100,
    PCH5 = 0b0101,
    PCH6 = 0b0110,
    PCH7 = 0b0111,
    PAGND = 0b1000,
    PAVDD = 0b1001,
    PREFIN_P = 0b1011,
    PREFIN_N = 0b1100,
    PTEMP_P = 0b1101,
    PTEMP_M = 0b1110,
    PINTERNAL_VCM = 0b1111,
    PIGNORE_MUX_VIN_P = 20 /* IGNORE - illegal value (largest + 5) */
}MUX_VIN_P; //Input Select for VIN+ 

typedef enum //Bit 3:0
{
    NCH0 = 0b0000,
    NCH1 = 0b0001,
    NCH2 = 0b0010,
    NCH3 = 0b0011,
    NCH4 = 0b0100,
    NCH5 = 0b0101,
    NCH6 = 0b0110,
    NCH7 = 0b0111,
    NAGND = 0b1000,
    NAVDD = 0b1001,
    NREFIN_P = 0b1011,
    NREFIN_N = 0b1100,
    NTEMP_P = 0b1101,
    NTEMP_M = 0b1110,
    NINTERNAL_VCM = 0b1111,
    IGNORE_MUX_VIN_N = 20 /* IGNORE - illegal value (largest + 5) */
}MUX_VIN_N; //Input Select for VIN- 

//Scan Register - 24-bit
typedef enum //Bit 23:21
{
    ND = 0, //No delay
    _8xDMCLK, //8 x DMCLOCKS delay between conversions
    _16xDMCLK, //16 x DMCLOCKS delay between conversions
    _32xDMCLK, //32 x DMCLOCKS delay between conversions
    _64xDMCLK, //64 x DMCLOCKS delay between conversions
    _128xDMCLK, //128 x DMCLOCKS delay between conversions
    _256xDMCLK, //256 x DMCLOCKS delay between conversions
    _512xDMCLK,  //512 x DMCLOCKS delay between conversions
    IGNORE_DLY = 12 /* IGNORE - illegal value (largest + 5) */
}DLY;  

typedef enum //Bit 15:0
{
    CH0 = 0x0,
    CH1 = 0x1,
    CH2 = 0x2,
    CH3 = 0x3,
    CH4 = 0x4,
    CH5 = 0x5,
    CH6 = 0x6,
    CH7 = 0x7,
    DIFF_A = 0x8,
    DIFF_B = 0x9,
    DIFF_C = 0xA,
    DIFF_D = 0xB,
    TEMP = 0xC,
    AVDD = 0xD,
    AVCM = 0xE,
    NONE = 0xF,
    IGNORE_SCAN_CH_SEL = 20 /* IGNORE - illegal value (largest + 5) */
}SCAN_CH_SEL; //Channel Selection for Scan Mode

// Timer, gaincal, offsetcal, lock, crccfg registers are not used in this project

/*
 * =================================================
 * 					Function Prototypes
 * =================================================
 */
//Layer 1 - Basic Read/Write Functions
void FAST_CMD(uint8_t CMD, uint16_t GPIO_Pin);
uint8_t MEM_RD8(uint16_t GPIO_Pin, uint8_t ADDR);
uint16_t MEM_RD16(uint16_t GPIO_Pin, uint8_t ADDR);
uint32_t MEM_RD24(uint16_t GPIO_Pin, uint8_t ADDR);
uint32_t MEM_RD32(uint16_t GPIO_Pin, uint8_t ADDR);
void MEM_WR8(uint16_t GPIO_Pin, uint8_t ADDR, uint8_t data);
void MEM_WR24(uint16_t GPIO_Pin, uint8_t ADDR, uint32_t data);

//Layer 2 - Config Register Functions
void CONF_CONFIG0_REG(uint16_t GPIO_Pin, VREF_SEL vref, AUXBIT aux, CLK_SEL clk, CURRENT_SINK_SEL cs, ADC_MODE mode);
void CONF_CONFIG1_REG(uint16_t GPIO_Pin, AMCLK_PRE_SEL amclk, OSR_SEL osr);
void CONF_CONFIG2_REG(uint16_t GPIO_Pin, BST_SEL bst, GAIN_SEL gain, AZ_MUX az_mux, AZ_REF az_ref);
void CONF_CONFIG3_REG(uint16_t GPIO_Pin, CONV_MODE conv_mode, DATA_FORMAT data_format, CRC_FORMAT crc_format, EN_CRCCOM en_crc, EN_OFFCAL en_offcal, EN_GAINCAL en_gaincal);
void CONF_IRQ_REG(uint16_t GPIO_Pin, IRQ_MODE1 irq_mode1, IRQ_MODE0 irq_mode0, EN_FASTCMD en_fastcmd, EN_STP en_stp);
void CONF_MUX_REG(uint16_t GPIO_Pin, MUX_VIN_N vin_n);
void CONF_SCAN_REG(uint16_t GPIO_Pin, DLY dly);

//Layer 3 - User Level Functions
void updateConfig0(uint16_t GPIO_Pin, VREF_SEL vref, AUXBIT aux, CLK_SEL clk, CURRENT_SINK_SEL cs, ADC_MODE mode); //Enter any setting that should not be changed as IGNORE
void updateConfig1(uint16_t GPIO_Pin, AMCLK_PRE_SEL amclk, OSR_SEL osr); //Enter any setting that should not be changed as IGNORE
void updateConfig2(uint16_t GPIO_Pin, BST_SEL bst, GAIN_SEL gain, AZ_MUX az_mux, AZ_REF az_ref); //Enter any setting that should not be changed as IGNORE
void updateConfig3(uint16_t GPIO_Pin, CONV_MODE conv_mode, DATA_FORMAT data, CRC_FORMAT crc_format, EN_CRCCOM en_crc, EN_OFFCAL en_offcal, EN_GAINCAL en_gaincal); //Enter any setting that should not be changed as IGNORE
void setScanMode(uint16_t GPIO_Pin, uint8_t channels); //Pass Channel bitmask from enum SCAN_CH_SE
int16_t singleRead(uint16_t GPIO_Pin, MUX_VIN_P channel);
void burstConversion(uint16_t GPIO_Pin, uint8_t adc_data[], uint8_t channels); //Pass Channel bitmask from enum SCAN_CH_SE
void initADC(uint16_t GPIO_Pin, VREF_SEL vref, AUXBIT aux, CLK_SEL clk, CURRENT_SINK_SEL cs, ADC_MODE mode, AMCLK_PRE_SEL amclk, OSR_SEL osr, BST_SEL bst, GAIN_SEL gain, AZ_MUX az_mux, AZ_REF az_ref, CONV_MODE conv_mode, DATA_FORMAT data_format, CRC_FORMAT crc_format, EN_CRCCOM en_crc, EN_OFFCAL en_offcal, EN_GAINCAL en_gaincal, IRQ_MODE1 irq_mode1, IRQ_MODE0 irq_mode0, EN_FASTCMD en_fastcmd, EN_STP stp, MUX_VIN_N vin_n, DLY dly);

//Interupt Functions
void ADC1_IRQ();
void ADC2_IRQ();

#endif /* INC_ADC_H_ */
