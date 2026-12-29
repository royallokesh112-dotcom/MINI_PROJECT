#ifndef AD_H
#define AD_H

#include "types.h"

/* Configure the ADC peripheral and input pins. */
void Init_ADC(void);

/* Read one channel; blocks until conversion completes. */
/* dval receives the raw value, eAR the scaled voltage. */
/* Both output pointers must be valid. */
void Read_ADC(u8 chNo, u16 *dval, f32 *eAR);

#endif /* AD_H */
