
/*
 * adc.c
 *
 *  Created on: 14 Jan 2026
 *      Author: brend
 */
 #include "adc.h"

 //Global Variables 
uint8_t config0_gl; //Store CONFIG0 register value for modifying later
uint8_t config1_gl;
uint8_t config2_gl;
uint8_t config3_gl;

uint8_t dataReadyByte = 0x00;
uint16_t adcData[8];

uint32_t adcRAW[8];

uint8_t dataFormat;

uint8_t int_counter = 0;

uint8_t die;

 //Layer 1 - Basic Read/Write Functions
void FAST_CMD(uint8_t CMD, uint16_t GPIO_Pin)
{
    uint8_t tx_buff[] = {CMD};
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, tx_buff, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_SET);
}

uint8_t MEM_RD8(uint16_t GPIO_Pin, uint8_t ADDR)
{
    uint8_t tx_buff[] = {CMD_RD8(ADDR), 0x00};
    uint8_t rx_buff[2] = {0};
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(&hspi1, tx_buff, rx_buff, 2, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_SET);
    return rx_buff[1];
}

uint16_t MEM_RD16(uint16_t GPIO_Pin, uint8_t ADDR)
{
    uint8_t tx_buff[] = {CMD_RD8(ADDR), 0x00, 0x00};
    uint8_t rx_buff[3] = {0};
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(&hspi1, tx_buff, rx_buff, 3, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_SET);
    return (rx_buff[1] << 8) | rx_buff[2];
}

uint32_t MEM_RD24(uint16_t GPIO_Pin, uint8_t ADDR)
{
    uint8_t tx_buff[] = {CMD_RD8(ADDR), 0x00, 0x00, 0x00};
    uint8_t rx_buff[4] = {0};
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(&hspi1, tx_buff, rx_buff, 4, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_SET);
    return (rx_buff[1] << 16) | (rx_buff[2] << 8) | rx_buff[3];
}

uint32_t MEM_RD32(uint16_t GPIO_Pin, uint8_t ADDR)
{
    uint8_t tx_buff[] = {CMD_RD8(ADDR), 0x00, 0x00, 0x00, 0x00};
    uint8_t rx_buff[5] = {0};
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(&hspi1, tx_buff, rx_buff, 5, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_SET);
    return (rx_buff[1] << 24) | (rx_buff[2] << 16) | (rx_buff[3] << 8) | rx_buff[4];
}

void MEM_WR8(uint16_t GPIO_Pin, uint8_t ADDR, uint8_t data)
{
    uint8_t tx_buff[] = {CMD_WR(ADDR), data};
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, tx_buff, 2, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_SET);
}

void MEM_WR24(uint16_t GPIO_Pin, uint8_t ADDR, uint32_t data)
{
    uint8_t tx_buff[] = {CMD_WR(ADDR), (data >> 16) & 0xFF, (data >> 8) & 0xFF, data & 0xFF};
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, tx_buff, 4, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_SET);
}

//Layer 2 - Config Register Functions
void CONF_CONFIG0_REG(uint16_t GPIO_Pin, VREF_SEL vref, AUXBIT aux, CLK_SEL clk, CURRENT_SINK_SEL cs, ADC_MODE mode)
{
    uint8_t config0 = (vref << 7) | (aux << 6) | (clk << 4) | (cs << 2) | (mode);
    MEM_WR8(GPIO_Pin, REG_CONFIG0, config0);
    config0_gl = config0; //Store value globally for later use
}

void CONF_CONFIG1_REG(uint16_t GPIO_Pin, AMCLK_PRE_SEL amclk, OSR_SEL osr)
{
    uint8_t config1 = (amclk << 5) | (osr);
    MEM_WR8(GPIO_Pin, REG_CONFIG1, config1);
    config1_gl = config1; //Store value globally for later use
}

void CONF_CONFIG2_REG(uint16_t GPIO_Pin, BST_SEL bst, GAIN_SEL gain, AZ_MUX az_mux, AZ_REF az_ref)
{
    uint8_t config2 = (bst << 6) | (gain << 3) | (az_mux << 2) | (az_ref << 1);
    MEM_WR8(GPIO_Pin, REG_CONFIG2, config2);
    config2_gl = config2; //Store value globally for later use
}

void CONF_CONFIG3_REG(uint16_t GPIO_Pin, CONV_MODE conv_mode, DATA_FORMAT data_format, CRC_FORMAT crc_format, EN_CRCCOM en_crc, EN_OFFCAL en_offcal, EN_GAINCAL en_gaincal)
{
    uint8_t config3 = (conv_mode << 6) | (data_format << 4) | (crc_format << 3) | (en_crc << 2) | (en_offcal << 1) | (en_gaincal);
    MEM_WR8(GPIO_Pin, REG_CONFIG3, config3);
    config3_gl = config3; //Store value globally for later use
    dataFormat = data_format;
}

void CONF_IRQ_REG(uint16_t GPIO_Pin, IRQ_MODE1 irq_mode1, IRQ_MODE0 irq_mode0, EN_FASTCMD en_fastcmd, EN_STP en_stp)
{
    uint8_t irq_reg = (irq_mode1 << 3) | (irq_mode0 << 2) | (en_fastcmd << 1) | (en_stp);
    MEM_WR8(GPIO_Pin, REG_IRQ, irq_reg);
}

void CONF_MUX_REG(uint16_t GPIO_Pin, MUX_VIN_N vin_n)
{
    uint8_t mux_reg = vin_n;
    MEM_WR8(GPIO_Pin, REG_MUX, mux_reg);   
}

void CONF_SCAN_REG(uint16_t GPIO_Pin, DLY dly)
{
    uint32_t scan_reg = (dly << 21); // Remaining bits are set to 0
    MEM_WR24(GPIO_Pin, REG_SCAN, scan_reg);
}

//Layer 3 - User Level Functions
void updateConfig0(uint16_t GPIO_Pin, VREF_SEL vref, AUXBIT aux, CLK_SEL clk, CURRENT_SINK_SEL cs, ADC_MODE mode) //Enter any setting that should not be changed as IGNORE
{
    uint8_t new_config0 = config0_gl; //Start with stored global value
    uint8_t vref_new;
    uint8_t aux_new;
    uint8_t clk_new;
    uint8_t cs_new;
    uint8_t mode_new;

    if (vref != IGNORE_VREF_SEL)
    {
        new_config0 &= 0b01111111; //Clear bits 7
        new_config0 |= (vref << 7);
    }
    if (aux != IGNORE_AUXBIT)
    {
        new_config0 &= 0b10111111; //Clear bit 6
        new_config0 |= (aux << 6);
    }
    if (clk != IGNORE_CLK_SEL)
    {
        new_config0 &= 0b11001111; //Clear bits 5:4
        new_config0 |= (clk << 4);
    }
    if (cs != IGNORE_CURRENT_SINK_SEL)
    {
        new_config0 &= 0b11110011; //Clear bits 3:2
        new_config0 |= (cs << 2);
    }
    if (mode != IGNORE_ADC_MODE)
    {
        new_config0 &= 0b11111100; //Clear bits 1:0
        new_config0 |= (mode);
    }

    MEM_WR8(GPIO_Pin, REG_CONFIG0, new_config0);
    config0_gl = new_config0; //Update global variable
}

void updateConfig1(uint16_t GPIO_Pin, AMCLK_PRE_SEL amclk, OSR_SEL osr) //Enter any setting that should not be changed as IGNORE
{
    uint8_t new_config1 = config1_gl; //Start with stored global value

    if (amclk != IGNORE_AMCLK_PRE_SEL)
    {
        new_config1 &= 0b00111111; //Clear bits 7:6
        new_config1 |= (amclk << 6);
    }
    if (osr != IGNORE_OSR_SEL)
    {
        new_config1 &= 0b11000011; //Clear bits 5:2
        new_config1 |= (osr << 2);
    }

    MEM_WR8(GPIO_Pin, REG_CONFIG1, new_config1);
    config1_gl = new_config1; //Update global variable
}

void updateConfig2(uint16_t GPIO_Pin, BST_SEL bst, GAIN_SEL gain, AZ_MUX az_mux, AZ_REF az_ref) //Enter any setting that should not be changed as IGNORE
{
    uint8_t new_config2 = config2_gl; //Start with stored global value

    if (bst != IGNORE_BST_SEL)
    {
        new_config2 &= 0b00111111; //Clear bits 7:6
        new_config2 |= (bst << 6);
    }
    if (gain != IGNORE_GAIN_SEL)
    {
        new_config2 &= 0b11000111; //Clear bits 5:3
        new_config2 |= (gain << 3);
    }
    if (az_mux != IGNORE_AZ_MUX)
    {
        new_config2 &= 0b11111011; //Clear bit 2
        new_config2 |= (az_mux << 2);
    }
    if (az_ref != IGNORE_AZ_REF)
    {
        new_config2 &= 0b11111101; //Clear bit 1
        new_config2 |= (az_ref << 1);
    }

    MEM_WR8(GPIO_Pin, REG_CONFIG2, new_config2);
    config2_gl = new_config2; //Update global variable
}

void updateConfig3(uint16_t GPIO_Pin, CONV_MODE conv_mode, DATA_FORMAT data, CRC_FORMAT crc_format, EN_CRCCOM en_crc, EN_OFFCAL en_offcal, EN_GAINCAL en_gaincal) //Enter any setting that should not be changed as IGNORE
{
    uint8_t new_config3 = config3_gl; //Start with stored global value

    if (conv_mode != IGNORE_CONV_MODE)
    {
        new_config3 &= 0b00111111; //Clear bits 7:6
        new_config3 |= (conv_mode << 6);
    }
    if (data != IGNORE_DATA_FORMAT)
    {
        new_config3 &= 0b11001111; //Clear bits 5:4
        new_config3 |= (data << 4);
    }
    if (crc_format != IGNORE_CRC_FORMAT)
    {
        new_config3 &= 0b11110111; //Clear bit 3
        new_config3 |= (crc_format << 3);
    }
    if (en_crc != IGNORE_EN_CRCCOM)
    {
        new_config3 &= 0b11111011; //Clear bit 2
        new_config3 |= (en_crc << 2);
    }
    if (en_offcal != IGNORE_EN_OFFCAL)
    {
        new_config3 &= 0b11111101; //Clear bit 1
        new_config3 |= (en_offcal << 1);
    }
    if (en_gaincal != IGNORE_EN_GAINCAL)
    {
        new_config3 &= 0b11111110; //Clear bit 0
        new_config3 |= (en_gaincal);
    }

    MEM_WR8(GPIO_Pin, REG_CONFIG3, new_config3);
    config3_gl = new_config3; //Update global variable
}

void setScanMode(uint16_t GPIO_Pin, uint8_t channels) //Pass Channel bitmask from enum SCAN_CH_SE
{
    uint32_t scan_reg = channels; // Remaining bits are set to 0 - will need to be updated for other scan settings
    MEM_WR24(GPIO_Pin, REG_SCAN, scan_reg);
}

int16_t singleRead(uint16_t GPIO_Pin, MUX_VIN_P channel)
{
    MEM_WR8(GPIO_Pin, REG_MUX, (channel << 4) | 0b1000); //Set MUX register for single-ended read - change if differential needed
    //HAL_Delay(500);
    //MEM_WR8(GPIO_Pin, REG_IRQ)
    FAST_CMD(CMD_CONV_START, GPIO_Pin); //Start conversion
    
    /*while (!(dataReadyByte & (1 << channel))) {
        // Poll until the bit corresponding to this channel is set
    	HAL_Delay(1);
    }*/

    uint8_t tx_buff[] = {CMD_RD(REG_ADCDATA), 0x00, 0x00};
    uint8_t rx_buff[3];
    uint8_t conversionReady = 1;
    while(conversionReady)
    {
    	conversionReady = (MEM_RD8(GPIO_Pin, REG_IRQ) >> 6) & 0x01;
    }

    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(&hspi1, tx_buff, rx_buff, 3, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, GPIO_Pin, GPIO_PIN_SET);


    //uint32_t adcValue = adcData[channel];
    uint16_t result;
    int16_t decodedResult;
    //dataReadyByte &= ~(1 << channel);

    switch (dataFormat)
    {
        case SIMPLE_16:
            result = ((((uint16_t)(rx_buff[1]) << 8) & 0x7FFF) | rx_buff[2]); //Remove sign extension - will need to be modified if negative voltage reading is required
            decodedResult = (result << 1);
            decodedResult = abs(decodedResult);
            break;
        case SIMPLE_32:
            //result = (uint16_t)((adcValue >> 16) & 0x80);
            break;
        case ADV_1:
           //Unsused AF tbh
           break;
        case ADV_2:
            result = (uint16_t)(((rx_buff[3] & 0x7F) << 8) | rx_buff[4]);
            break;
        default:
            result = 0; //Error case
            break;
    }
    return decodedResult;
}

void burstConversion(uint16_t GPIO_Pin, uint8_t adc_data[], uint8_t channels) //Pass Channel bitmask from enum SCAN_CH_SE
{
    FAST_CMD(CMD_CONV_START, GPIO_Pin);

    while (dataReadyByte != 0)
    {
        for (uint8_t ch = 0; ch < 8; ch++)
        {
            if (dataReadyByte & (1 << ch))
            {
                int16_t adcValue = adcRAW[ch];
                switch (dataFormat)
                {
                    case SIMPLE_16:
                        adc_data[ch] = (uint16_t)(adcValue & 0xFF); //Remove sign extension - will need to be modified if negative voltage reading is required
                        break;
                    case SIMPLE_32:
                        adc_data[ch] = (uint16_t)((adcValue >> 16) & 0xFF);
                        break;
                    case ADV_1:
                       //Unsused AF tbh
                       break;
                    case ADV_2:
                        adc_data[ch] = (uint16_t)(adcValue & 0xFF);
                        break;
                    default:
                        adc_data[ch] = 0; //Error case
                        break;
                }
                dataReadyByte &= ~(1 << ch); //Clear bit after reading
            }
        }
    }
}


void adcInitSingleConv(uint16_t GPIO_Pin)
{
	CONF_CONFIG0_REG(GPIO_Pin, VREF_SEL_INT, AUXBIT_, CLK_INT_NPIN, NC, STANDBY);
	CONF_CONFIG1_REG(GPIO_Pin, MCLK, OSR256);
	CONF_CONFIG2_REG(GPIO_Pin, BST1_0, G1_0, MUXAZ_0, REFAZ_0);
	CONF_CONFIG3_REG(GPIO_Pin, ONESHOT_STANDBY, SIMPLE_16, CRC_32, CRC_EN_0, OFFCAL_DIS, GAINCAL_DIS);
	CONF_IRQ_REG(GPIO_Pin, IRQ_EN, LOGIC_HI, FASTCMD_EN, STP_DIS);
	CONF_MUX_REG(GPIO_Pin, NAGND);
	CONF_SCAN_REG(GPIO_Pin, ND);
	setScanMode(GPIO_Pin, 0x00);
	HAL_Delay(50);
}

void scanAll(uint16_t GPIO_Pin, int16_t rx_buff[])
{
	rx_buff[0] = singleRead(GPIO_Pin, PCH0);
	rx_buff[1] = singleRead(GPIO_Pin, PCH1);
	rx_buff[2] = singleRead(GPIO_Pin, PCH2);
	rx_buff[3] = singleRead(GPIO_Pin, PCH3);
	rx_buff[4] = singleRead(GPIO_Pin, PCH4);
	rx_buff[5] = singleRead(GPIO_Pin, PCH5);
	rx_buff[6] = singleRead(GPIO_Pin, PCH6);
	rx_buff[7] = singleRead(GPIO_Pin, PCH7);
}

void ADC1_IRQ()
{
	/*if(int_counter > 0)
	{
		die+=1;
	}
    uint8_t tx_buff[] = {CMD_RD(REG_ADCDATA), 0x00, 0x00, 0x00, 0x00};
    uint8_t rx_buff[5];
    HAL_GPIO_WritePin(GPIOA, ADC_1_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(&hspi1, tx_buff, rx_buff, 5, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, ADC_1_CS_Pin, GPIO_PIN_SET);

    uint8_t channel = rx_buff[1] >> 5;
    dataReadyByte |= 1 << channel; // Set all channel bits to indicate data is ready :)

    int_counter+=1;*/
}

void ADC2_IRQ()
{
    uint8_t tx_buff[] = {CMD_RD(REG_ADCDATA), 0x00, 0x00, 0x00, 0x00};
    uint8_t rx_buff[5];
    HAL_GPIO_WritePin(GPIOA, ADC_2_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(&hspi1, tx_buff, rx_buff, 5, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, ADC_2_CS_Pin, GPIO_PIN_SET);

    uint8_t channel = rx_buff[1] >> 5;
    dataReadyByte |= 1 << channel; // Set all channel bits to indicate data is ready :)
}

