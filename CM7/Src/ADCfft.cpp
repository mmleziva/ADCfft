#include "main.h"
#include "ADCfft.h"

alignas(32) static uint16_t adc1DmaBuffer[DMA_WORDS_PER_ADC];
static volatile  uint16_t Buffers[2][SAMPLES];
static volatile uint8_t flag;
static volatile uint32_t adc1HalfCallbacks, adc1FullCallbacks;

static void invalidateDmaCache(uint16_t *buffer, uint16_t offset, uint16_t count)
{
	uintptr_t addr = (uintptr_t)&buffer[offset];
	uintptr_t alignedAddr = addr & ~(uintptr_t)31U;
	uintptr_t endAddr = addr + ((uintptr_t)count * sizeof(buffer[0]));
	uintptr_t alignedEnd = (endAddr + 31U) & ~(uintptr_t)31U;

	SCB_InvalidateDCache_by_Addr((uint32_t *)alignedAddr,
	                             (int32_t)(alignedEnd - alignedAddr));
	__DSB();
	__ISB();
}

void startDMA(ADC_HandleTypeDef *hadc)
{
	if (hadc->Instance == ADC1)
	  {

		if (HAL_ADC_Start_DMA(hadc, (uint32_t *)adc1DmaBuffer, DMA_WORDS_PER_ADC) != HAL_OK)
		{
			Error_Handler();
		}
	  }
}

void rebuf(uint16_t *DmaBuffer)
{
		uint16_t Index =  0; // poč. index  vzorku v DMA bufferu,
	      for (int i = 0; i<SAMPLES ; i++)
	      {                                   //na konci cyklu for evenIndex = evenIndex+2;

	            		      Buffers[0][i] = DmaBuffer[Index];
	            		      Index++;
	            		      Buffers[1][i] = DmaBuffer[Index];
	            		      Index++;
	      }
}

extern "C" void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef *hadc)
{
  if (hadc->Instance == ADC1)
  {
      invalidateDmaCache(adc1DmaBuffer, 0, DMA_HALF_WORDS);
      adc1HalfCallbacks++;
      flag = 1;
      rebuf(adc1DmaBuffer);
  }
}

extern "C" void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{

	  if (hadc->Instance == ADC1)
	  {
	      invalidateDmaCache(adc1DmaBuffer, DMA_HALF_WORDS, DMA_HALF_WORDS);
	      adc1FullCallbacks++;
	      flag = 2;
	      rebuf(&adc1DmaBuffer[DMA_HALF_WORDS]);
	}
}


void readADCDMA()
{
	if(flag > 0)
	{
		//invalidateDmaCacheFlag(flag);//zahodí cache pro dmabuffer, náležící flag
			    flag = 0; // vynuluje flag pro dalsi mereni

	}
}
