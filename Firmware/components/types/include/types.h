#ifndef TYPES_H_
#define TYPES_H_

#include <stdint.h>
#include <stdbool.h> // fa comodo

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef float f32;
typedef double f64;

typedef u8 gpio_pin_t;
typedef u16 analog_t;
typedef u16 RX_FIFO_FULL_THR_t;

#endif