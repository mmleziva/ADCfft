#ifndef ADCFFT_H
#define ADCFFT_H

#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

void startDMA(ADC_HandleTypeDef *hadc);
void DMAready(void);

#ifdef __cplusplus
}
#endif

#endif /* ADCFFT_H */
