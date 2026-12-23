/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include <stdio.h>
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */


#define ADDRESS 0x4E
#define RS 0x00
#define R_W 0x01
#define E 0x02
// HAL에 전달할 주소


/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

uint8_t contr = 0x08;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */








/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

USART_HandleTypeDef husart3;

/* USER CODE BEGIN PV */
uint8_t data = 0x38;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void string(char *late_night);
void DWT_Delay_Init(void);
void delay_us(uint32_t us);
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART3_Init(void);
/* USER CODE BEGIN PFP */




int __io_putchar(int ch)
{
    HAL_USART_Transmit(&husart3, (uint8_t *)&ch, 1, 100);
    return ch;
}



void commend(uint8_t Ins_data)
{

	contr &= ~(1 << RS);  // 0000_0100
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
//	printf("RS비트 셋 Ox08 : %x\r\n", contr);


	contr &= ~(1 << R_W);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
//	printf("RW비트 셋 Ox08 : %x\r\n", contr);


	contr |= (1 << E);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
//	printf("E비트 셋 Ox0C : %x\r\n", contr);
	delay_us(50);

	contr |= Ins_data;
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
//	printf("명령어 데이터 셋 %x : %x\r\n",Ins_data, contr);
	HAL_Delay(5);


	contr &= ~(1 << E);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
//	printf("E비트 low 셋 : %x\r\n\n", contr);

	contr = 0x08;
}




void commend_4bit(uint8_t Interp_4bit_data)
{

//====================== 상위 4비트 전송  ==========================
//	printf("====================== 상위 4비트 전송  ==========================\r\n");
	contr &= ~(1 << RS);  // 0000_0100
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
//	printf("RS비트 셋 Ox08 : %x\r\n", contr);

	contr &= ~(1 << R_W);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
//	printf("RW비트 셋 Ox08 : %x\r\n", contr);

	contr |= (1 << E);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
//	printf("E비트 셋 Ox0C : %x\r\n", contr);
	delay_us(50);


	contr |= (Interp_4bit_data & 0xF0);
//	printf("contr확인  0x5d이어야함 : %x\r\n", contr);
	HAL_I2C_Master_Transmit	(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
	HAL_Delay(5);

	contr &= ~(1 << E);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
//	printf("E비트 low 셋 : %x\r\n\n", contr);


//====================== 하위 4비트 전송  ==========================

//	printf("====================== 하위 4비트 전송  ==========================\r\n");
	contr &= ~(1 << RS);  // 0000_0100
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
//	printf("RS비트 셋 Ox08 : %x\r\n", contr);

	contr &= ~(1 << R_W);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
//	printf("RW비트 셋 Ox08 : %x\r\n", contr);

	contr |= (1 << E);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
//	printf("E비트 셋 Ox0C : %x\r\n", contr);
	delay_us(50);


	contr &= 0x0F;       // 상위4bit clear

	contr |= (Interp_4bit_data << 4);
//	printf("contr확인  0x6d이어야함 : %x\r\n", contr);
	HAL_I2C_Master_Transmit	(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
	HAL_Delay(5);


	contr &= ~(1 << E);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
//	printf("E비트 low 셋 : %x\r\n\n", contr);

	contr = 0x08;


}


void position(uint8_t x, uint8_t y)
{
	commend_4bit(0x80|x*0x40 + y);
}







void lcd_init(void)
{
//	printf("=================초기화 시작====================\r\n");
	commend(0x30);
	HAL_Delay(4);
	commend(0x30);
	HAL_Delay(4);
	commend(0x30);
	HAL_Delay(4);

//========= 4비트 통신 며령 ============
//	printf("=========4비트 통신 며령 ============\r\n");
	commend(0x20);
	HAL_Delay(2);


//========= 줄 갯수 및 폰트 크기 ==========
//	printf("=========줄 갯수 및 폰트 크기 ============\r\n");
	commend_4bit(0x28);
	HAL_Delay(2);


//========= display on/off ===========
//	printf("=========display on/off ============\r\n");
	commend_4bit(0x0F);
	HAL_Delay(5);

//========= display clear ============
//	printf("=========display clear============\r\n");
	commend_4bit(0x01);
	HAL_Delay(5);

//========= entry mode set ===========
//	printf("=========entry mode set ============\r\n");
	commend_4bit(0x02);
	HAL_Delay(5);
}

uint8_t word;


void lcd_write(uint8_t word)
{


//====================== 문자 상위 4비트 전송  ==========================
	contr |= (1 << RS);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);


	contr &= ~(1 << R_W);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);


	contr |= (1 << E);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
	delay_us(50);



	contr |= (word & 0xF0);
//	printf("contr확인  0x5d이어야함 : %x\r\n", contr);
	HAL_I2C_Master_Transmit	(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
	HAL_Delay(5);


	contr &= ~(1 << E);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);


//====================== 문자 하위 4비트 전송  ==========================

	contr |= (1 << RS);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);


	contr &= ~(1 << R_W);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);


	contr |= (1 << E);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
	HAL_Delay(5);


	contr &= 0x0F;       // 상위4bit clear

	contr |= (word << 4);
//	printf("contr확인  0x6d이어야함 : %x\r\n", contr);
	HAL_I2C_Master_Transmit	(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);
	HAL_Delay(5);

	contr &= ~(1 << E);
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS, &contr , sizeof(contr), 1000);

	contr = 0x08;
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
  MX_I2C1_Init();
  MX_USART3_Init();
  DWT_Delay_Init();
  lcd_init();
  /* USER CODE BEGIN 2 */




  position(1,0);          //처음 시작하는 줄

  //Do wishes upon your nights reach your dreams with me?
//  Help you wake up under morning ray yeah
//  know you're the same every night, wishing to see Brightest lights on and through my heart enlightened by you Telling me your love all through Late night calls You're what I dream of baby Close my eyes and here you come Smile like I do for you This can't be sympathy All the things you'd do for me Reciprocate my love It's to do everything for you All for you Girl, tell me what the tune now should be We'll sing it out our hearts, let me hear Ain't no need to speed it up, your love is just in time Synced with mine babe You ain't gotta worry bout none of my dreams no more You're right here, who is my dream at night So I'm praying again That nothing scares you at the moment you're alone When I hear your breath come through Late night calls You're what I dream of baby Close my eyes and here you come Smile like I do for you This can't be sympathy All the things you'd do for me Reciprocate my love It's to do everything for you I'll do for you I'll be there where you layEvery night and other days Still beside your palms I'll be waiting for your call for you


  char lyric[] = "Do wishes upon your nights reach your dreams with me? Help you wake up under morning ray yeah cause I know you're the same every night, wishing to see Brightest lights on and through my heart enlightened by you Telling me your love all through Late night calls You're what I dream of baby Close my eyes and here you come Smile like I do for you This can't be sympathy All the things you'd do for me Reciprocate my love It's to do everything for you All for you Girl, tell me what the tune now should be We'll sing it out our hearts, let me hear Ain't no need to speed it up, your love is just in time Synced with mine babe You ain't gotta worry bout none of my dreams no more You're right here, who is my dream at night So I'm praying again That nothing scares you at the moment you're alone When I hear your breath come through Late night calls You're what I dream of baby Close my eyes and here you come Smile like I do for you This can't be sympathy All the things you'd do for me Reciprocate my love It's to do everything for you I'll do for you I'll be there where you layEvery night and other days Still beside your palms I'll be waiting for your call for you";

//  while(lyric != ' ')



  unsigned int lyric_num_sum = 0;
  unsigned int empty_space =16;
  unsigned int lyric_line_word_sum = 0;
  unsigned int linechange = 1;
  unsigned char lift_lyric_save_spac[16];
  unsigned int lift_lyric_save_spac_index = 0;
  unsigned char word_leng = 0;

  uint8_t width_len = 15;

//  width_len - sizeof(lyric[])
  for(int i = 0; i < 16; i++)
	  lift_lyric_save_spac[i] = ' ';


  printf("================================노래 시작========================================\r\n\n");
//  string(lyric);
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while(1)
  {
    /* USER CODE END WHILE */
//============================단어 수 세기===================================
	  printf("============단어 수 세기============\r\n\n");
	  while(lyric[lyric_num_sum] != ' ')                             //공백 문자 받으면 탈출
	  {
			  word_leng += sizeof(lyric[lyric_num_sum]);            // 공백문자 전까지 단어길이 저장
			  lyric_num_sum++;
			  if(lyric[lyric_num_sum] == '\0')
				  break;
	  }

	  word_leng += sizeof(lyric[lyric_num_sum]);
	  lyric_num_sum++;
	  printf("단어 수 : %d\r\n\n", word_leng);
//========================================================================
	  lyric_num_sum -= word_leng;                                   //단어 세면 서 올라간 인덱스 다시 빼주기
	  printf("empty space : %d  word_leng : %d \r\n\n", empty_space, word_leng);
//============================공백, 단어 분기문 ===================================
	  printf("===========공백에 단어가 안 들어갈 때===========\r\n\n");
	  if(empty_space < word_leng)
	  {
		  printf("===========라인 확인===========\r\n\n");
		  printf("라인 확인 : %d \r\n\n", linechange);
//===========================줄 바꿈 ===================================
		  printf("===========줄 바꿈===========\r\n\n");
		  if(linechange == 0)
		  {
			  linechange = 1;
			  position(linechange,0);
		  }
		  else
		  {
			  linechange = 0;
			  position(linechange,0);
		  }
//===========================아랫 문장 올려 출력 ==========================
		  printf("=============아랫문장 올려출력===========\r\n\n");

		  for(int i = 0; i < lift_lyric_save_spac_index; i++)
		  {
			  printf("아랫문장 올려출력 %d : %c \r\n\n", i, lift_lyric_save_spac[i]);
			  lcd_write(lift_lyric_save_spac[i]);

		  }
//====================================================================


//==========================나머지 공백 출력 ==========================
		  int uplin_empty = (16 - lift_lyric_save_spac_index);

		  if(uplin_empty > 0)
		  {
			  printf("나머지 공백 출력 %d \r\n\n", uplin_empty);

			  printf("=============나머지 공백 출력============\r\n\n");
			  for(int i = 0; i < uplin_empty ; i++)
			  {
				  printf("나머지 공백 출력 %d \r\n\n", i);
				  lcd_write(' ');
			  }
		   }
//==========================나머지 공백 출력 ==========================


//========================== lift_lyric_save_spac 초기화==========================
		  for(int i = 0; i < 16; i++)
			  lift_lyric_save_spac[i] = ' ';
//========================== lift_lyric_save_spac_index 초기화==========================
		  lift_lyric_save_spac_index = 0;
//====================================================================
		  printf("===========라인 확인===========\r\n\n");
		  printf("라인 확인 : %d \r\n\n", linechange);
//=======================한줄 초기화================================
//		  for(int i = 0; i < 16; i++)
//		  {
//			  lift_lyric_save_spac[i] = ' ';
//		  }
//=======================한줄 초기화================================

//==========================줄 바꿈 ===================================
		  printf("===========줄 바꿈===========\r\n\n");
		  if(linechange == 0)
		  {
			  linechange = 1;
			  position(linechange,0);
		  }
		  else
		  {
			  linechange = 0;
			  position(linechange,0);
		  }
 //===========================줄 바꿈 ===================================
 //========================== 한줄 클리어 ================================
		  for(int i = 0; i < 16; i++)
		  {

			  lcd_write(' ');

		  }

//===========================맨 앞으로 돌아오기 ===================================
		  position(linechange,0);
 //====================================================================
//===========================empty_space 16으로 초기화 =========================
		  empty_space = 16;
		  printf("===========empty_space 16으로 초기화 ===========\r\n\n");
		  printf("empty_space : %d\r\n\n", empty_space);

		  printf("===========줄에서 문장 길이===========\r\n\n");
		  printf("줄에서 문장 길이 : %d\r\n\n", lyric_line_word_sum);
		  for(int i = 0; i <= word_leng; i++)
		  {
			  lcd_write(lyric[lyric_num_sum]);                   //문자 출력


			  lift_lyric_save_spac[lift_lyric_save_spac_index] = lyric[lyric_num_sum];

			  lift_lyric_save_spac_index++;


			  printf("===========줄 바꾸기전 문자상수 출력===========\r\n\n");
			  printf("문자상수 출력 : %c\r\n\n", lyric[lyric_num_sum]);
			  lyric_line_word_sum += sizeof(lyric[lyric_num_sum]);            // 가사의 인덱스의 사이즈를 sum에 계속 더한다.
			  printf("=========== 줄 바꾸기전 줄에서 문장 길이===========\r\n\n");
			  printf("줄에서 문장 길이 : %d\r\n\n", lyric_line_word_sum);
			  lyric_num_sum++;               //문자 상승
			  printf("===========줄 바꾸기전 현재 문자상수 알려주는 인덱스===========\r\n\n");
			  printf("줄에서 문장 길이 : %d\r\n\n", lyric_num_sum);
			  printf("===========empty_space ===========\r\n\n");
			  printf("empty_space : %d\r\n\n", empty_space);
			  if(lyric[lyric_num_sum] == '\0')
				  break;
		  }
		  empty_space -= word_leng;                            //빈 문자공간수에 단어 수 빼기

//===========================줄에서 문장길이 으로 초기화 =========================
		  printf("===========줄에서 문장길이 으로 초기화===========\r\n\n");
		  lyric_line_word_sum = 0;
		  printf("lyric_line_word_sum : %d\r\n\n", lyric_line_word_sum);


		  if(lyric[lyric_num_sum] == '\0')
			  break;



	  }
//============================단어보다 길때 ===================================
	  else
	  {
		  if(lyric[lyric_num_sum] == '\0')
			  break;
		  else
		  {
			  for(int i = 0; i < word_leng; i++)
			  {

//============================단어 출력 ===================================
				  lcd_write(lyric[lyric_num_sum]);
				  printf("===========문자상수 출력===========\r\n\n");
				  printf("문자상수 출력 : %c\r\n\n", lyric[lyric_num_sum]);
//============================ 줄에서의 문장길이 상승 ===================================
				  lyric_line_word_sum += sizeof(lyric[lyric_num_sum]);            // 가사의 인덱스의 사이즈를 sum에 계속 더한다.
				  printf("=========== 시1발 줄에서 문장 길이===========\r\n\n");
				  printf("줄에서 문장 길이 : %d\r\n\n", lyric_line_word_sum);
//============================한줄 저장 ===================================

				  lift_lyric_save_spac[lift_lyric_save_spac_index] = lyric[lyric_num_sum];

				  printf("=========== 한줄 저장===========\r\n\n");
				  for(int i = 0; i < 16; i++)
				  {
					  printf("줄에 저장된거 %d : %c \r\n\n",i, lift_lyric_save_spac[i]);
				  }
			  	  printf("인덱스 확인 :%d  \r\n\n", lift_lyric_save_spac_index);
				  lift_lyric_save_spac_index++;


//=======================================================================
				  lyric_num_sum++;                        //문자 상승
				  printf("===========현재 문자상수 알려주는 인덱스===========\r\n\n");
				  printf("현재 문자상수 알려주는 인덱스 : %d\r\n\n", lyric_num_sum);
				  printf("=========== ㅅ1ㅂ empty_space ===========\r\n\n");
				  printf("empty_space : %d\r\n\n", empty_space);
//============================문장이 끝나면 탈출 ===================================
				  if(lyric[lyric_num_sum] == '\0')
					  break;

				  printf("===========라인 확인===========\r\n\n");
				  printf("라인 확인 : %d \r\n\n", linechange);
			  }
			  empty_space -= word_leng;
			  printf("===========for문 탈출확인 ===========\r\n\n");

			  printf("===========라인 확인===========\r\n\n");
			  printf("라인 확인 : %d \r\n\n", linechange);
		  }
	  }
	  if(lyric[lyric_num_sum] == '\0')
		  break;
	  word_leng = 0;     //단어길이 0으로 초기화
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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}



//--------------------------string fuction-------------------------



void string(char * late_night)
{
	  int i = 0;

	  while(late_night[i] != '\0')
	  {
		  lcd_write(late_night[i]);
		  i++;
	  }
}



















//--------------------------delay fuction-------------------------


void DWT_Delay_Init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * (SystemCoreClock / 1000000U);
    while ((DWT->CYCCNT - start) < ticks)
    {
        __NOP();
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

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief USART3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART3_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  husart3.Instance = USART3;
  husart3.Init.BaudRate = 115200;
  husart3.Init.WordLength = USART_WORDLENGTH_8B;
  husart3.Init.StopBits = USART_STOPBITS_1;
  husart3.Init.Parity = USART_PARITY_NONE;
  husart3.Init.Mode = USART_MODE_TX_RX;
  husart3.Init.CLKPolarity = USART_POLARITY_LOW;
  husart3.Init.CLKPhase = USART_PHASE_1EDGE;
  husart3.Init.CLKLastBit = USART_LASTBIT_DISABLE;
  if (HAL_USART_Init(&husart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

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
#ifdef USE_FULL_ASSERT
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
