/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ili9341.h"
#include "touch.h"
#include<string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define SHT31_ADDRESS 0x44 << 1 // �?ịa chỉ I2C
#define SHT31_CMD_MEASURE_HIGHREP 0x2C06
#define LCD_BASE0 						((uint32_t)0x60000000)
#define LCD_BASE1 						((uint32_t)0x60080000)

#define LCD_BL_ON() 					HAL_GPIO_WritePin(LCD_BL_GPIO_Port, LCD_BL_Pin, GPIO_PIN_SET)
#define LCD_BL_OFF()					HAL_GPIO_WritePin(LCD_BL_GPIO_Port, LCD_BL_Pin, GPIO_PIN_RESET)

#define min(a,b) 						(((a)<(b))?(a):(b) )
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

SPI_HandleTypeDef hspi2;

UART_HandleTypeDef huart1;

SRAM_HandleTypeDef hsram1;

/* USER CODE BEGIN PV */
float temperature = 0, humidity = 0;
uint32_t lasttime=0;
uint32_t lastime1=0;
int date;

struct Data
 {
  float temp;
  float humi;
  int dd;
  int mm;
  int yy;
  int likes;
 };

struct Data_now
 {
  float temp;
  float humi;
  int likes;
  int flag_d;
 };
struct Data_now recv1;

struct sent_Data
{
	struct Data data[7];
	 int fldone;
};
struct sent_Data recv;

 struct Data_city
 {
   int ID_city;
 };
struct Data_city sent;
struct Data_city sent1;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_FSMC_Init(void);
static void MX_SPI2_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_I2C1_Init(void);
/* USER CODE BEGIN PFP */
void ScreenMain(void);
void ScreenSelectMenu(void);
void ScreenMenu(void);

void SHT31_Init()
{

    uint8_t reset_cmd[] = {0x30, 0xA2};
    HAL_I2C_Master_Transmit(&hi2c1, SHT31_ADDRESS, reset_cmd, 2, HAL_MAX_DELAY);
    HAL_Delay(10);
}

//Hàm đọc cảm biến SHT31
void SHT31_Read_Temp_Hum(float *temperature, float *humidity)
{
    uint8_t cmd[] = {0x2C, 0x06};
    uint8_t data[6];

    // Gửi lệnh đo
    HAL_I2C_Master_Transmit(&hi2c1, SHT31_ADDRESS, cmd, 2, HAL_MAX_DELAY);
    HAL_Delay(15); // Ch�? đo xong

    // �?�?c dữ liệu
    HAL_I2C_Master_Receive(&hi2c1, SHT31_ADDRESS, data, 6, HAL_MAX_DELAY);

    // Kiểm tra CRC nếu cần

    // Tính toán nhiệt độ
    uint16_t raw_temp = (data[0] << 8) | data[1];
    *temperature = -45 + (175 * (float)raw_temp / 65535.0);

    // Tính toán độ ẩm
    uint16_t raw_humidity = (data[3] << 8) | data[4];
    *humidity = 100 * (float)raw_humidity / 65535.0;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == USART1)
	{//HAL_UART_Receive_IT(&huart1,(uint8_t *) &recv, sizeof(recv));

	}
}
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART1) {

    }
}
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_FSMC_Init();
  MX_SPI2_Init();
  MX_USART1_UART_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */

lcdInit();
lcdSetOrientation(0);
lcdBacklightOn();
TouchCalibrate();

SHT31_Init();
ScreenMenu();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

    /* USER CODE END WHILE */
	 // HAL_UART_Receive_IT(&huart1,(uint8_t*)&recv, sizeof(struct Data));
    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief SPI2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI2_Init(void)
{

  /* USER CODE BEGIN SPI2_Init 0 */

  /* USER CODE END SPI2_Init 0 */

  /* USER CODE BEGIN SPI2_Init 1 */

  /* USER CODE END SPI2_Init 1 */
  /* SPI2 parameter configuration*/
  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_MASTER;
  hspi2.Init.Direction = SPI_DIRECTION_2LINES;
  hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi2.Init.NSS = SPI_NSS_SOFT;
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_64;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi2.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI2_Init 2 */

  /* USER CODE END SPI2_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 9600;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LCD_BL_Pin|TOUCH_CS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : PA6 */
  GPIO_InitStruct.Pin = GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : TC_PEN_Pin */
  GPIO_InitStruct.Pin = TC_PEN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(TC_PEN_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LCD_BL_Pin TOUCH_CS_Pin */
  GPIO_InitStruct.Pin = LCD_BL_Pin|TOUCH_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* FSMC initialization function */
static void MX_FSMC_Init(void)
{

  /* USER CODE BEGIN FSMC_Init 0 */

  /* USER CODE END FSMC_Init 0 */

  FSMC_NORSRAM_TimingTypeDef Timing = {0};

  /* USER CODE BEGIN FSMC_Init 1 */

  /* USER CODE END FSMC_Init 1 */

  /** Perform the SRAM1 memory initialization sequence
  */
  hsram1.Instance = FSMC_NORSRAM_DEVICE;
  hsram1.Extended = FSMC_NORSRAM_EXTENDED_DEVICE;
  /* hsram1.Init */
  hsram1.Init.NSBank = FSMC_NORSRAM_BANK1;
  hsram1.Init.DataAddressMux = FSMC_DATA_ADDRESS_MUX_DISABLE;
  hsram1.Init.MemoryType = FSMC_MEMORY_TYPE_SRAM;
  hsram1.Init.MemoryDataWidth = FSMC_NORSRAM_MEM_BUS_WIDTH_16;
  hsram1.Init.BurstAccessMode = FSMC_BURST_ACCESS_MODE_DISABLE;
  hsram1.Init.WaitSignalPolarity = FSMC_WAIT_SIGNAL_POLARITY_LOW;
  hsram1.Init.WrapMode = FSMC_WRAP_MODE_DISABLE;
  hsram1.Init.WaitSignalActive = FSMC_WAIT_TIMING_BEFORE_WS;
  hsram1.Init.WriteOperation = FSMC_WRITE_OPERATION_ENABLE;
  hsram1.Init.WaitSignal = FSMC_WAIT_SIGNAL_DISABLE;
  hsram1.Init.ExtendedMode = FSMC_EXTENDED_MODE_DISABLE;
  hsram1.Init.AsynchronousWait = FSMC_ASYNCHRONOUS_WAIT_DISABLE;
  hsram1.Init.WriteBurst = FSMC_WRITE_BURST_DISABLE;
  hsram1.Init.PageSize = FSMC_PAGE_SIZE_NONE;
  /* Timing */
  Timing.AddressSetupTime = 1;
  Timing.AddressHoldTime = 15;
  Timing.DataSetupTime = 5;
  Timing.BusTurnAroundDuration = 0;
  Timing.CLKDivision = 16;
  Timing.DataLatency = 17;
  Timing.AccessMode = FSMC_ACCESS_MODE_A;
  /* ExtTiming */

  if (HAL_SRAM_Init(&hsram1, &Timing, NULL) != HAL_OK)
  {
    Error_Handler( );
  }

  /* USER CODE BEGIN FSMC_Init 2 */

  /* USER CODE END FSMC_Init 2 */
}

/* USER CODE BEGIN 4 */
void ScreenOpen(void)
{

}
void ScreenMenu(void)
{
	lcdFillRGB(COLOR_BLACK);
	lcdFillRoundRect(60, 25,120, 60, 10, COLOR_GREEN);
	lcdSetCursor(80,40);
	lcdSetTextFont(&Font16);
	lcdSetTextColor(COLOR_MAGENTA, COLOR_GREEN);
	lcdPrintf("WEATHER \r\n");
	lcdSetCursor(80,55);
	lcdPrintf("TRACKER \r\n");
	lcdFillRoundRect(20, 120,200, 40, 10, COLOR_GREEN);
	lcdSetCursor(50, 135);
	lcdSetTextFont(&Font16);
	lcdSetTextColor(COLOR_MAGENTA, COLOR_GREEN);
	lcdPrintf("SELECT CITY\r\n");
	int16_t x=0,y=0;
//	char coortinates[14];
	while(1)
	{

		if(TouchGetCalibratedPoint(&x, &y))
	{
//		lcdDrawPixel(x,y,COLOR_WHITE);
//		sprintf(coortinates,"X:%06i",x);
//									lcdSetCursor(250,200);
//									lcdPrintf(coortinates);
//
//									sprintf(coortinates,"Y:%06i",y);
//									lcdSetCursor(250,215);
//									lcdPrintf(coortinates);
		if(x>=20&&x<220&&y>=120&&y<160)
		{
			ScreenSelectMenu();
			break;
		}

	}
	}

}
void ScreenSelectMenu(void)
{
	    lcdFillRGB(COLOR_BLACK);
		lcdFillRoundRect(60, 25,120, 60, 10, COLOR_GREEN);
		lcdSetCursor(80,40);
		lcdSetTextFont(&Font16);
		lcdSetTextColor(COLOR_MAGENTA, COLOR_GREEN);
		lcdPrintf("WEATHER \r\n");
		lcdSetCursor(80,55);
		lcdPrintf("TRACKER \r\n");
		lcdFillRoundRect(20, 120,200, 180, 10, COLOR_GREEN);
		lcdSetCursor(80,140);
		lcdSetTextFont(&Font20);
		lcdSetTextColor(COLOR_MAGENTA, COLOR_GREEN);
		lcdPrintf("Ha Noi\r\n");
		lcdSetCursor(80,180);
		lcdPrintf("London\r\n");
		lcdSetCursor(50,220);
		lcdPrintf("Ho Chi Minh\r\n");
		lcdSetCursor(60,260);
		lcdPrintf("Melbourne\r\n");
		int16_t x=0,y=0;
//		char coortinates[14];
		while(1)
		{

			if(TouchGetCalibratedPoint(&x, &y))
			{
//				sprintf(coortinates,"X:%06i",x);
//							lcdSetCursor(250,200);
//							lcdPrintf(coortinates);
//
//							sprintf(coortinates,"Y:%06i",y);
//							lcdSetCursor(250,215);
//							lcdPrintf(coortinates);
//				lcdDrawPixel(x,y,COLOR_RED);
				if(x>=20&&x<220&&y>120&&y<155)//Vùng chọn city HA Noi
				{
					sent.ID_city=0;
					date=0;
					HAL_UART_Transmit_IT(&huart1, (uint8_t*)&sent, sizeof(struct Data_city));
					ScreenWait();
					break;
				}
				if(x>=20&&x<220&&y>155&&y<195)//Vùng chọn city London
				{
					sent.ID_city=1;
					date=0;
					HAL_UART_Transmit_IT(&huart1, (uint8_t*)&sent, sizeof(struct Data_city));
					ScreenWait();
					break;
				}
				if(x>=20&&x<220&&y>195&&y<235)
				{
					sent.ID_city=2;
					date=0;
					HAL_UART_Transmit_IT(&huart1, (uint8_t*)&sent, sizeof(struct Data_city));
					ScreenWait();
					break;
				}
				if(x>=20&&x<220&&y>235&&y<300)
				{
					sent.ID_city=3;
					date=0;
					HAL_UART_Transmit_IT(&huart1, (uint8_t*)&sent, sizeof(struct Data_city));
					ScreenWait();
					break;
				}
			}
		}

}
void ScreenWait(void)
{
	lcdFillRGB(COLOR_BLACK);

				switch(sent.ID_city)
				{
				case 0:
					lcdSetCursor(80,30);
					lcdSetTextFont(&Font20);
					lcdSetTextColor(COLOR_RED, COLOR_BLACK);
					lcdPrintf("Cho xiu\r\n");
					lcdFillRoundRect(20, 120,200, 68, 10, COLOR_RED);
					lcdSetTextFont(&Font20);
					lcdSetCursor(50, 130);
					lcdSetTextColor(COLOR_BLACK, COLOR_RED);
					lcdPrintf("Welcome to");
					lcdSetCursor(80,164);
					lcdPrintf("Ha Noi");
					lcdDrawImage(0,189, &bmHanoi);
				       break;
				   case 1:
					   lcdSetCursor(80,30);
					   lcdSetTextFont(&Font20);
					   lcdSetTextColor(COLOR_GRAY_200, COLOR_BLACK);
					   lcdPrintf("Cho xiu\r\n");
					   lcdFillRoundRect(20, 120,200, 68, 10, COLOR_GRAY_200);
					   lcdSetTextFont(&Font20);
					   lcdSetCursor(50, 130);
					   lcdSetTextColor(COLOR_BLACK, COLOR_GRAY_200);
					   lcdPrintf("Welcome to");
					   lcdSetCursor(80,164);
					   lcdPrintf("London");
					   lcdDrawImage(0,189, &bmLondon);
				       break;
				   case 2:
					   lcdSetCursor(80,30);
					   lcdSetTextFont(&Font20);
					   lcdSetTextColor(COLOR_YELLOW, COLOR_BLACK);
					   lcdPrintf("Cho xiu\r\n");
					   lcdFillRoundRect(20, 120,200, 68, 10, COLOR_YELLOW);
					  lcdSetTextFont(&Font20);
					 lcdSetCursor(40, 130);
					 lcdSetTextColor(COLOR_BLACK, COLOR_YELLOW);
					 lcdPrintf("Welcome to");
					 lcdSetCursor(50,164);
					lcdPrintf("Ho Chi Minh");
					lcdDrawImage(0,189, &bmHCM);
				       break;
				   case 3:
					   lcdSetCursor(80,30);
					   lcdSetTextFont(&Font20);
					   lcdSetTextColor(COLOR_THEME_SKYBLUE_ACCENT, COLOR_BLACK);
					   lcdPrintf("Cho xiu\r\n");
					   lcdFillRoundRect(20, 120,200, 68, 10, COLOR_THEME_SKYBLUE_ACCENT);
					  lcdSetTextFont(&Font20);
					  lcdSetCursor(40, 130);
					  lcdSetTextColor(COLOR_BLACK, COLOR_THEME_SKYBLUE_ACCENT);
					  lcdPrintf("Welcome to");
					  lcdSetCursor(60,164);
					  lcdPrintf("Melbourne");
					  lcdDrawImage(0,189, &bmMel);
				       break;
				   default:

				       break;
				}
				//Vòng lặp nhận UART từ ESP32
               while(1)
                {
            	   HAL_UART_Receive_IT(&huart1,(uint8_t*)&recv, sizeof(struct sent_Data));
            	   //Nếu nhận Cờ từ UART về thì dừng nhận UART
            	   if(recv.fldone==1)
                	{
            		   HAL_UART_AbortReceive_IT(&huart1);//Câu lệnh không nhận UART để tránh nhận dữ liệu rác
            		   HAL_Delay(2000);
                		ScreenMain();//Chuyển màn hình
                	}
                }



}
void ScreenMain(void)
{
int likes=recv.data[date].likes;
float temp=recv.data[date].temp;
float humi=recv.data[date].humi;
int flag=1;
char citynam[13];
lcdSetTextFont(&Font16);
//Set tên thành phố và màu nền thoe từng thành phố
switch(sent.ID_city)
{
case 0:
       strcpy(citynam, "Hanoi");
       lcdFillRGB(COLOR_RED);
       lcdSetCursor(100, 15);
       lcdSetTextColor(COLOR_BLACK, COLOR_RED);
       lcdPrintf(citynam);
       lcdSetCursor(100,30);
       lcdPrintf("%02d/%02d/%04d",recv.data[date].dd,recv.data[date].mm,recv.data[date].yy);
       break;
   case 1:
       strcpy(citynam, "London");
       lcdFillRGB(COLOR_GRAY_200);
       lcdSetCursor(100, 15);
       lcdSetTextColor(COLOR_BLACK, COLOR_GRAY_200);
       lcdPrintf(citynam);
       lcdSetCursor(100,30);
       lcdPrintf("%02d/%02d/%04d",recv.data[date].dd,recv.data[date].mm,recv.data[date].yy);
       break;
   case 2:
       strcpy(citynam, "Ho Chi Minh");
       lcdFillRGB(COLOR_YELLOW);
       lcdSetCursor(100, 15);
       lcdSetTextColor(COLOR_BLACK, COLOR_YELLOW);
       lcdPrintf(citynam);
       lcdSetCursor(100,30);
       lcdPrintf("%02d/%02d/%04d",recv.data[date].dd,recv.data[date].mm,recv.data[date].yy);
       break;
   case 3:
       strcpy(citynam, "Melbourne");
       lcdFillRGB(COLOR_THEME_SKYBLUE_ACCENT);
       lcdSetCursor(100, 15);
       lcdSetTextColor(COLOR_BLACK,COLOR_THEME_SKYBLUE_ACCENT);
       lcdPrintf(citynam);
       lcdSetCursor(100,30);
       lcdPrintf("%02d/%02d/%04d",recv.data[date].dd,recv.data[date].mm,recv.data[date].yy);
       break;
   default:
       strcpy(citynam, "Unknown");
       break;
}
//Nút BACK
lcdFillRoundRect(20, 15,60, 40, 10, COLOR_BLACK);
lcdSetCursor(30,28);
lcdSetTextFont(&Font16);
lcdSetTextColor(COLOR_MAGENTA, COLOR_BLACK);
lcdPrintf("BACK\r\n");

recv.fldone=0;//Trả cờ về 0


//Vùng hiển thị Nhiệt độ,Độ ẩm của ESP32 trả về
lcdSetTextColor(COLOR_MAGENTA, COLOR_BLACK);
lcdFillRoundRect(20,100,116,100, 10, COLOR_BLACK);
lcdFillRoundRect(140,100,90,100, 10, COLOR_BLACK);
lcdSetCursor(25, 110);
lcdPrintf("City:");
lcdSetTextFont(&Font20);
		lcdSetCursor(25, 135);
			lcdPrintf("%.2f",temp);
			lcdDrawCircle(95, 135, 2, COLOR_MAGENTA);
			lcdSetCursor(98, 135);
			lcdPrintf("C");
			lcdSetCursor(50,169 );
			lcdPrintf("%.2f% %",humi);


//Vùng hiển thị nhiệt độ ,độ ẩm do SHT31 trả về
			SHT31_Read_Temp_Hum(&temperature, &humidity);
			lcdSetTextFont(&Font16);
			lcdSetCursor(145, 110);
					lcdPrintf("Local:");
					lcdSetCursor(145,135);
					lcdPrintf("%.2f",temperature);
					lcdDrawCircle(200, 135, 1,COLOR_MAGENTA);
					lcdSetCursor(202, 135);
					lcdPrintf("C");
					lcdSetCursor(155,169);
					lcdPrintf("%.2f% %",humidity);

	//Hiển thị các nút ngày
	lcdSetTextFont(&Font16);
	lcdFillRoundRect(20, 220, 40, 40, 10, COLOR_BLACK);
	lcdFillRoundRect(70, 220, 40, 40, 10, COLOR_BLACK);
	lcdFillRoundRect(120, 220, 40, 40, 10, COLOR_BLACK);
	lcdFillRoundRect(170, 220, 40, 40, 10, COLOR_BLACK);
	lcdFillRoundRect(40,270, 40, 40, 10, COLOR_BLACK);
	lcdFillRoundRect(100,270, 40, 40, 10, COLOR_BLACK);
	lcdFillRoundRect(160,270, 40, 40, 10, COLOR_BLACK);

	//Trả về ngày
	//Nếu đã chọn ngày đó thì mất ô
	//0:Ẩn D1 đến 6:Ẩn D7
	switch(date)
	{
	case 0:
//		lcdSetCursor(30, 235);
//		lcdPrintf("D1");

		lcdSetCursor(80, 235);
		lcdPrintf("D2");

		lcdSetCursor(130, 235);
		lcdPrintf("D3");

		lcdSetCursor(180, 235);
		lcdPrintf("D4");

		lcdSetCursor(50, 285);
		lcdPrintf("D5");

		lcdSetCursor(110, 285);
		lcdPrintf("D6");

		lcdSetCursor(170, 285);
		lcdPrintf("D7");
		break;
	case 1:
			lcdSetCursor(30, 235);
			lcdPrintf("D1");

//			lcdSetCursor(80, 235);
//			lcdPrintf("D2");

			lcdSetCursor(130, 235);
			lcdPrintf("D3");

			lcdSetCursor(180, 235);
			lcdPrintf("D4");

			lcdSetCursor(50, 285);
			lcdPrintf("D5");

			lcdSetCursor(110, 285);
			lcdPrintf("D6");

			lcdSetCursor(170, 285);
			lcdPrintf("D7");
			break;
	case 2:
			lcdSetCursor(30, 235);
			lcdPrintf("D1");

			lcdSetCursor(80, 235);
			lcdPrintf("D2");

//			lcdSetCursor(130, 235);
//			lcdPrintf("D3");

			lcdSetCursor(180, 235);
			lcdPrintf("D4");

			lcdSetCursor(50, 285);
			lcdPrintf("D5");

			lcdSetCursor(110, 285);
			lcdPrintf("D6");

			lcdSetCursor(170, 285);
			lcdPrintf("D7");
			break;
	case 3:
			lcdSetCursor(30, 235);
			lcdPrintf("D1");

			lcdSetCursor(80, 235);
			lcdPrintf("D2");

			lcdSetCursor(130, 235);
			lcdPrintf("D3");

//			lcdSetCursor(180, 235);
//			lcdPrintf("D4");

			lcdSetCursor(50, 285);
			lcdPrintf("D5");

			lcdSetCursor(110, 285);
			lcdPrintf("D6");

			lcdSetCursor(170, 285);
			lcdPrintf("D7");
			break;
	case 4:
			lcdSetCursor(30, 235);
			lcdPrintf("D1");

			lcdSetCursor(80, 235);
			lcdPrintf("D2");

			lcdSetCursor(130, 235);
			lcdPrintf("D3");

			lcdSetCursor(180, 235);
			lcdPrintf("D4");

//			lcdSetCursor(50, 285);
//			lcdPrintf("D5");

			lcdSetCursor(110, 285);
			lcdPrintf("D6");

			lcdSetCursor(170, 285);
			lcdPrintf("D7");
			break;
	case 5:
			lcdSetCursor(30, 235);
			lcdPrintf("D1");

			lcdSetCursor(80, 235);
			lcdPrintf("D2");

			lcdSetCursor(130, 235);
			lcdPrintf("D3");

			lcdSetCursor(180, 235);
			lcdPrintf("D4");

			lcdSetCursor(50, 285);
			lcdPrintf("D5");

//			lcdSetCursor(110, 285);
//			lcdPrintf("D6");

			lcdSetCursor(170, 285);
			lcdPrintf("D7");
			break;
	case 6:
			lcdSetCursor(30, 235);
			lcdPrintf("D1");

			lcdSetCursor(80, 235);
			lcdPrintf("D2");

			lcdSetCursor(130, 235);
			lcdPrintf("D3");

			lcdSetCursor(180, 235);
			lcdPrintf("D4");

			lcdSetCursor(50, 285);
			lcdPrintf("D5");

			lcdSetCursor(110, 285);
			lcdPrintf("D6");

//			lcdSetCursor(170, 285);
//			lcdPrintf("D7");
			break;
	default:

	       break;
	}

int16_t x=0,y=0;
int set_time=500;
//		char coortinates[14];

while(1)
{
	if(TouchGetCalibratedPoint(&x, &y))
	{
//		sprintf(coortinates,"X:%06i",x);
//	lcdSetCursor(250,200);
//	lcdPrintf(coortinates);
//	sprintf(coortinates,"Y:%06i",y);
//	lcdSetCursor(250,215);
//	lcdPrintf(coortinates);lcdDrawPixel(x,y,COLOR_RED);
	if(x>20 && x<80 &&y>15 && y<55)//Vị trí nút Back
	{
		ScreenSelectMenu();
		break;
	}
	else if(x>=20 && x<60 && y>220 && y<260&&date!=0)//Vị trí D1
	{
		date=0;

		ScreenMain();
		break;
	}
	else if(x>=70 && x<110 && y>220 && y<260&&date!=1)//Vị trí D2
		{
			date=1;

			ScreenMain();
			break;
		}
	else if(x>=120 && x<160 && y>220 && y<260&&date!=2)//Vị trí D3
		{

			date=2;

			ScreenMain();
			break;
		}
	else if(x>=170 && x<210 && y>220 && y<260&&date!=3)//Vị trí D4
		{

			date=3;

			ScreenMain();
			break;
		}
	else if(x>=40 && x<80 && y>270 && y<310&&date!=4)//Vị trí D5
		{

			date=4;

			ScreenMain();
			break;
		}
	else if(x>100 && x<140 && y>270 && y<310&&date!=5)//Vị trí D6
		{

			date=5;

			ScreenMain();
			break;
		}
	else if(x>160 && x<200 && y>270 && y<310&&date!=6)//Vị trí D7
		{
			date=6;

			ScreenMain();
			break;
		}
	else if(x>20 && x<126 &&y>100&&y<200 && flag==0)
	{
		lcdFillRoundRect(20,100,116,100, 10, COLOR_BLACK);
		lcdSetTextFont(&Font16);
		lcdSetCursor(25, 110);
		lcdPrintf("City:");
		lcdSetTextFont(&Font20);
		lcdSetCursor(25, 135);
			lcdPrintf("%.2f",temp);
			lcdDrawCircle(95, 135, 2, COLOR_MAGENTA);
			lcdSetCursor(98, 135);
			lcdPrintf("C");
			lcdSetCursor(50,169 );
			lcdPrintf("%.2f% %",humi);
			HAL_Delay(200);
			flag=1;
	}
	else if(x>20 && x<126 &&y>100&&y<200 && flag==1)
	{
		lcdFillRoundRect(20,100,116,100, 10, COLOR_BLACK);
		switch(likes)
		{
		case 1:
			lcdDrawImage(26, 101, &bmSun);
			break;
		case 2:
			lcdDrawImage(26, 101, &bmCloud);
			break;
		case 3:
			lcdDrawImage(26, 101, &bmRain);
			break;
		case 4:
			lcdDrawImage(26, 101, &bmSnow);
			break;
		case 5:
			lcdDrawImage(26, 101, &bmFoggy);
			break;
		}
		HAL_Delay(200);
					flag=0;
	}
	}
	//Tập lệnh gọi cập nhật sensor đọc nhiệt độ,độ ẩm
	if(HAL_GetTick()-lasttime>=2000)
		{
			SHT31_Read_Temp_Hum(&temperature, &humidity);
			lcdSetTextFont(&Font16);
			lcdSetCursor(145, 110);
					lcdPrintf("Local:");
					lcdSetCursor(145,135);
					lcdPrintf("%.2f",temperature);
					lcdDrawCircle(200, 135, 1,COLOR_MAGENTA);
					lcdSetCursor(202, 135);
					lcdPrintf("C");
					lcdSetCursor(155,169);
					lcdPrintf("%.2f% %",humidity);
					lasttime = HAL_GetTick();
		}
	if(HAL_GetTick()-lastime1 >=set_time&& date==0)
	{
		sent1.ID_city=sent.ID_city+4;
	HAL_Delay(100);
	recv1.flag_d=0;
	HAL_UART_Transmit_IT(&huart1, (uint8_t*)&sent1, sizeof(struct Data_city));
		while(1)
		{
			HAL_UART_Receive_IT(&huart1, (uint8_t*)&recv1,sizeof(recv1));
			if(recv1.flag_d==1)
			{
				HAL_UART_AbortReceive_IT(&huart1);
				break;
			}
		}
			temp=recv1.temp;
			humi=recv1.humi;
			likes=recv1.likes;
			lcdFillRoundRect(20,100,116,100, 10, COLOR_BLACK);
					lcdSetTextFont(&Font16);
					lcdSetCursor(25, 110);
					lcdPrintf("City:");
					lcdSetTextFont(&Font20);
					lcdSetCursor(25, 135);
						lcdPrintf("%.2f",temp);
						lcdDrawCircle(95, 135, 2, COLOR_MAGENTA);
						lcdSetCursor(98, 135);
						lcdPrintf("C");
						lcdSetCursor(50,169 );
						lcdPrintf("%.2f% %",humi);
//						lcdSetCursor(20, 80);
//						lcdPrintf("Likes:%d",likes);
						HAL_Delay(200);
						flag=1;
						lastime1=HAL_GetTick();
						set_time=60000;
	}
}
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
