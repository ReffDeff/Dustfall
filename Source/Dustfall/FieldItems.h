#pragma once
#include "CoreMinimal.h"
struct FFindInfo
{
    const TCHAR* Name;
    const TCHAR* Detail;
    const TCHAR* Hex;
    int Limit;
};
static const FFindInfo Finds[]={
    {TEXT("Аптечка"),TEXT("Бинты и антисептик"),TEXT("D94B39"),3},
    {TEXT("Вода"),TEXT("Фляга чистой воды"),TEXT("37B6CF"),5},
    {TEXT("Лом"),TEXT("Стальные пластины для ремонта"),TEXT("E99D43"),10},
    {TEXT("Батарея"),TEXT("Элемент питания для техники"),TEXT("91BE60"),5}
};

