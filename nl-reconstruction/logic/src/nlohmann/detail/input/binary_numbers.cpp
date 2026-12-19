#include "../../../../headers/exports.h"
#include "../../../../headers/globals.h"
#include "../../../../headers/binary_numbers.h"

namespace recovered::binary_numbers {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41543190 (orig @ 0x41543190)
// nl.bin · x86 0x41543190–0x415432dd
// UNSURE: Чтение и изменение состояния проверены по x86. Внешняя диагностика и исходный прототип адаптированы.
// load in headers/binary_numbers.h consumes one byte at a time.
// The output word stays unchanged if the input ends early.
bool readDword(Reader& r, uint32_t& out) {
    uint64_t value = 0;
    if (!load(r,4,false,value)) return false;
    out = uint32_t(value);
    return true;
}

// FUN_415435e0 (orig @ 0x415435e0)
// nl.bin · x86 0x415435e0–0x4154361f
// UNSURE: Чтение и изменение состояния проверены по x86. Внешняя диагностика и исходный прототип адаптированы.
// load in headers/binary_numbers.h consumes one byte at a time.
// The output word stays unchanged if the input ends early.
bool readByte(Reader& r, uint8_t& out) {
    uint64_t value = 0;
    if (!load(r,1,false,value)) return false;
    out = uint8_t(value);
    return true;
}

// FUN_41544190 (orig @ 0x41544190)
// nl.bin · x86 0x41544190–0x415442e5
// UNSURE: Чтение и изменение состояния проверены по x86. Внешняя диагностика и исходный прототип адаптированы.
// load in headers/binary_numbers.h consumes one byte at a time.
// The output word stays unchanged if the input ends early.
bool readBsonDword(Reader& r, uint32_t& out) {
    uint64_t value = 0;
    if (!load(r,4,true,value)) return false;
    out = uint32_t(value);
    return true;
}

// FUN_415442f0 (orig @ 0x415442f0)
// nl.bin · x86 0x415442f0–0x4154439b
// UNSURE: Чтение и изменение состояния проверены по x86. Внешняя диагностика и исходный прототип адаптированы.
// load in headers/binary_numbers.h consumes one byte at a time.
// The output word stays unchanged if the input ends early.
bool readQword(Reader& r, uint64_t& out) {
    uint64_t value = 0;
    if (!load(r,8,false,value)) return false;
    out = uint64_t(value);
    return true;
}

// FUN_41545260 (orig @ 0x41545260)
// nl.bin · x86 0x41545260–0x415452fb
// UNSURE: Чтение и изменение состояния проверены по x86. Внешняя диагностика и исходный прототип адаптированы.
// load in headers/binary_numbers.h consumes one byte at a time.
// The output word stays unchanged if the input ends early.
bool readWord(Reader& r, uint16_t& out) {
    uint64_t value = 0;
    if (!load(r,2,false,value)) return false;
    out = uint16_t(value);
    return true;
}

// FUN_41545300 (orig @ 0x41545300)
// nl.bin · x86 0x41545300–0x4154535f
// UNSURE: Знак накладывает вызывающая процедура. Имя функции масштабирования предполагается по поведению.
// The sign is handled by the caller at 0x415492e0.
double halfMagnitude(uint16_t word) {
    unsigned exponent = (word >> 10) & 31;
    unsigned fraction = word & 1023;
    if (exponent == 31) {
        // QNaN at 0x4209e560, +infinity at 0x4209e568.
        return fraction ? __builtin_nan("") : __builtin_inf();
    }
    unsigned mantissa = exponent ? 1024 + fraction : fraction;
    int power = exponent ? int(exponent) - 25 : -24;
    // UNSURE: 0x4203217b has the observed argument shape of ldexp.
    return power >= 0 ? double(mantissa) * (1u << power)
                      : double(mantissa) / (1u << -power);
}

// FUN_41551310 (orig @ 0x41551310)
// nl.bin · x86 0x41551310–0x415514d3
// UNSURE: Обработчик исключений заменён функцией обратного вызова.
template<class OnError>
bool checkInput(const string_reader::Reader& r, unsigned format,
                const char* field, OnError onError) {
    if (r.current != 0xffffffffu) return true;
    // The branch at 0x41551404 forwards the callback result.
    return onError(0x6e, r.attempts, format, field);
}

}

// VA -> name -> status
// 0x41543190 -> readDword -> restored
// 0x415435e0 -> readByte -> restored
// 0x41544190 -> readBsonDword -> restored
// 0x415442f0 -> readQword -> restored
// 0x41545260 -> readWord -> restored
// 0x41545300 -> halfMagnitude -> restored
// 0x41551310 -> checkInput -> partial
