#ifndef ADCFFT_H
#define ADCFFT_H

#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif
#define SAMPLES  16
#define CHANNELS_PER_ADC  2
#define DMA_HALF_WORDS  (SAMPLES * CHANNELS_PER_ADC)
#define DMA_WORDS_PER_ADC (DMA_HALF_WORDS * 2)
void startDMA(ADC_HandleTypeDef *hadc);
void readADCDMA();

#ifdef __cplusplus
}
#endif

#endif /* ADCFFT_H */
