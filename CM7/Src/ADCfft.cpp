#include "main.h"
#include "ADCfft.h"

alignas(32) static uint16_t adc1DmaBuffer[DMA_WORDS_PER_ADC];
static volatile uint8_t flags;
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

extern "C" void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef *hadc)
{
  if (hadc->Instance == ADC1)
  {
      invalidateDmaCache(adc1DmaBuffer, 0, DMA_WORDS_PER_ADC / 2);
      adc1HalfCallbacks++;
      flags = 1;
  }
}

extern "C" void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{

	  if (hadc->Instance == ADC1)
	  {
	      invalidateDmaCache(adc1DmaBuffer, DMA_WORDS_PER_ADC / 2, DMA_WORDS_PER_ADC / 2);
	      adc1FullCallbacks++;
	      flags = 2;

	}
}

void DMAready(void)
{
	if (flags > 0)
	{
			printf("%ld\n",adc1HalfCallbacks);
			flags=0;
	}
}
