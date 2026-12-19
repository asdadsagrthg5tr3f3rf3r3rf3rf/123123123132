#include "../../headers/exports.h"
#include "../../headers/globals.h"

namespace recovered::runtime_exceptions {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_412a24c0 (orig @ 0x412a24c0)
// Ghidra L9880–9894
// UNSURE: Три слова объекта воспроизведены по стеку. Имя класса по одной таблице не доказано.
auto throwArrayLength(auto& s) {
    s.initialiseException(0x4205a0c0u, "bad array new length", 0);
    s.raise(0x421baf9cu);
}

// FUN_413be780 (orig @ 0x413be780)
// Ghidra L8531–8545
// UNSURE: Три слова объекта воспроизведены по стеку. Имя класса по одной таблице не доказано.
auto throwBadCast(auto& s) {
    s.initialiseException(0x420668d0u, "bad cast", 0);
    s.raise(0x421c548cu);
}

// FUN_414965b0 (orig @ 0x414965b0)
// Ghidra L21663–21677
// UNSURE: Три слова объекта воспроизведены по стеку. Имя класса по одной таблице не доказано.
auto throwEmptyObject(auto& s) {
    s.initialiseException(0x4206c120u, nullptr, 0);
    s.raise(0x421cb4fcu);
}

// FUN_41b65350 (orig @ 0x41b65350)
// Ghidra L19381–19395
// UNSURE: Нулевые параметры похожи на повторный выброс MSVC.
auto copyGlobalOrRethrow(auto& s) {
    if (s.flag) s.raise(0,0);
    s.out = s.indirectAt(0x421b8d0cu, s.globalWords);
    return s.outputAddress;
}

// FUN_41bd6bc0 (orig @ 0x41bd6bc0)
// Ghidra L15170–15184
// UNSURE: Три слова объекта воспроизведены по стеку. Имя класса по одной таблице не доказано.
auto throwEmptyCallback(auto& s) {
    s.initialiseException(0x420f9018u, nullptr, 0);
    s.raise(0x42226978u);
}

// FUN_41da8afc (orig @ 0x41da8afc)
// Ghidra L8513–8525
// UNSURE: Тип кода ошибки и размер таблиц не подтверждены.
auto throwIndexedSystemError(auto& s) {
    auto message = s.messages[s.index];
    auto detail = s.FUN_41da8b31(message);
    s.FUN_41da8b37(s.codes[s.index], detail, message);
    s.raise(0x42203d7cu);
}

// FUN_41da8cb0 (orig @ 0x41da8cb0)
// Ghidra L22514–22522
// UNSURE: Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте.
auto throwAllocationFailure(auto& s) {
    s.FUN_41da8c98();
    s.raise(0x42231ea8u);
}

// FUN_41da8ccd (orig @ 0x41da8ccd)
// Ghidra L8438–8446
// UNSURE: Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте.
auto throwFirstMessageError(auto& s) {
    s.FUN_41da8dc9(s.arg);
    s.raise(0x42231ec4u);
}

// FUN_41da8ced (orig @ 0x41da8ced)
// Ghidra L8424–8432
// UNSURE: Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте.
auto throwSecondMessageError(auto& s) {
    s.FUN_41da8e03(s.arg);
    s.raise(0x42231f00u);
}

// FUN_41da8d0d (orig @ 0x41da8d0d)
// Ghidra L9795–9803
// UNSURE: Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте.
auto throwThirdMessageError(auto& s) {
    s.FUN_41da8e3d(s.arg);
    s.raise(0x42231f3cu);
}

// FUN_41da8d2d (orig @ 0x41da8d2d)
// Ghidra L16363–16371
// UNSURE: Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте.
auto throwCustomMessageError(auto& s) {
    s.FUN_41b5f930(s.arg);
    s.raise(0x42220a30u);
}

// FUN_41da8dac (orig @ 0x41da8dac)
// Ghidra L16873–16881
// UNSURE: Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте.
auto throwMissingCallable(auto& s) {
    s.FUN_41da8d4d();
    s.raise(0x42231f78u);
}

// FUN_41da8e77 (orig @ 0x41da8e77)
// Ghidra L17334–17342
// UNSURE: Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте.
auto throwRegexError(auto& s) {
    s.constructRegexError(s.arg);
    s.raise(0x42231fb0u);
}

// FUN_41da9213 (orig @ 0x41da9213)
// Ghidra L17779–17840
// UNSURE: Модель повторного выброса. Работа со стеком и временем жизни сокращена.
auto copyAndRaiseException(auto& s) {
    if (!s.record) return s.emptyException();
    auto record = s.copyRecord();
    if (record.code == 0xe06d7363u && record.count == 3 &&
        ((record.magic >= 0x19930520u && record.magic <= 0x19930522u) ||
          record.magic == 0x01994000u)) {
        if (!record.object || !record.hasCatchableType()) s.FUN_4202f699();
        record.object = s.copyExceptionObject(record);
    }
    s.indirectAt(0x421b8f14u, record);
}

// FUN_41dcd210 (orig @ 0x41dcd210)
// Ghidra L24015–24062
// UNSURE: Пара косвенных вызовов похожа на вход и выход из блокировки.
auto routeRuntimeDiagnostic(auto& s) {
    if (s.words[0] != 3) {
        if (s.DAT_425189d0 != 2) s.FUN_41de9820(s.initializer);
        s.indirectAt(0x421b8d4cu, s.lock);
        bool suppress = s.DAT_425189e0 > 0;
        s.indirectAt(0x421b8ec4u, s.lock);
        if (suppress) return;
    }
    s.indirectAt(0x42262904u, s.words[0], s.words[1], s.words[2], s.words + 3);
    if (s.words[0] == 3) {
        s.FUN_41dcd470(s.words[1], s.words[2], s.words + 3);
        s.raise(0x42232544u);
    }
}

// FUN_41e024ec (orig @ 0x41e024ec)
// Ghidra L21028–21036
// UNSURE: Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте.
auto throwArrayLengthFromHelper(auto& s) {
    s.FUN_41da8937();
    s.raise(0x421baf9cu);
}

// FUN_41e52010 (orig @ 0x41e52010)
// Ghidra L22233–22243
// UNSURE: Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте.
auto throwLibraryError(auto& s) {
    s.FUN_41e50fc0();
    s.raise(0x4223664cu);
}

// FUN_41f70f90 (orig @ 0x41f70f90)
// Ghidra L15577–15585
// UNSURE: Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте.
auto throwComError(auto& s) {
    s.constructComError(s.result, s.info, 0);
    s.raise(0x42237814u);
}

// FUN_4200a118 (orig @ 0x4200a118)
// r2 / SDK / traces
// UNSURE: Финальный вызов. Более ранняя ветвь способна заменить метаданные.
template<class Listing>
void raiseCppExceptionTail(Listing& s, VA32 object, VA32 metadata) {
    const auto magic = metadata && (s.byte(metadata) & 8) ? 0x01994000u : 0x19930520u;
    const uint32_t params[] = {magic, object, metadata};
    s.indirect_at(0x421b8f14u, 0xe06d7363u, 1, 3, params);
}

// FUN_4200a6db (orig @ 0x4200a6db)
// Ghidra L9159–9205
// UNSURE: Смысл флагов выведен по MSVC RTTI. Вспомогательные обходы классов не декомпилированы.
auto adjustDynamicCast(auto& s) {
    if (!s.object) return 0u;
    auto rtti = s.loadRtti(s.object);
    auto base = s.completeObject(rtti);
    auto match = !(rtti.flags & 1) ? s.FUN_4200a92b(rtti, s.from)
               : !(rtti.flags & 2) ? s.FUN_4200aa14()
               : s.FUN_4200aafd(base, rtti, s.from, s.object - base - s.delta, s.to);
    if (match) return base + s.pmdOffset(base, match + 8);
    if (s.reference) throw "Bad dynamic_cast!";
    return 0u;
}

// FUN_42035c07 (orig @ 0x42035c07)
// Ghidra L9809–9826
// UNSURE: Обе ветви не возвращаются по Ghidra. Данные CRT см. в листинге.
auto recordThreadException(auto& s) {
    if (s.threadData().word(0x1c) != 0) return s.FUN_4202f699();
    s.FUN_4204c87e();
    s.threadData().word(0x1c) = s.argument;
    s.raise(0, 0);
}

// FUN_42035fb6 (orig @ 0x42035fb6)
// Ghidra L11395–11583
// UNSURE: Сводка разбора исключений. Не воспроизводит поиск обработчиков и раскрутку стека.
auto dispatchExceptionState(auto& s) {
    if (s.state < -1 || s.state >= s.stateCount) return s.invalidState();
    if (s.code == 0xe06d7363u && s.parameterCount == 3)
        s.inspectCppException();
    s.inspectThreadState();
    s.selectHandler();
}

}

// VA -> name -> status
// 0x412a24c0 -> throwArrayLength -> partial
// 0x413be780 -> throwBadCast -> partial
// 0x414965b0 -> throwEmptyObject -> partial
// 0x41b65350 -> copyGlobalOrRethrow -> partial
// 0x41bd6bc0 -> throwEmptyCallback -> partial
// 0x41da8afc -> throwIndexedSystemError -> partial
// 0x41da8cb0 -> throwAllocationFailure -> partial
// 0x41da8ccd -> throwFirstMessageError -> partial
// 0x41da8ced -> throwSecondMessageError -> partial
// 0x41da8d0d -> throwThirdMessageError -> partial
// 0x41da8d2d -> throwCustomMessageError -> partial
// 0x41da8dac -> throwMissingCallable -> partial
// 0x41da8e77 -> throwRegexError -> partial
// 0x41da9213 -> copyAndRaiseException -> partial
// 0x41dcd210 -> routeRuntimeDiagnostic -> partial
// 0x41e024ec -> throwArrayLengthFromHelper -> partial
// 0x41e52010 -> throwLibraryError -> partial
// 0x41f70f90 -> throwComError -> partial
// 0x4200a118 -> raiseCppExceptionTail -> partial
// 0x4200a6db -> adjustDynamicCast -> partial
// 0x42035c07 -> recordThreadException -> partial
// 0x42035fb6 -> dispatchExceptionState -> partial
