# Dustfall | Тестовая локация

Unreal Engine 5.8.4, Windows x64, C++.

Для сборки нужны Visual Studio с C++ для игр, Windows SDK и Git LFS. Выполни git lfs pull в папке клона. Открой Dustfall.uproject, подтверди сборку модуля и нажми Play. Если при восстановлении сессии открылась другая карта, выбери Content → Maps → Outpost. Выдели Traveler в Outliner и нажми F, чтобы приблизиться к нему в редакторе.

WASD — ходьба. Колесо мыши — масштаб. Персонаж поворачивается в сторону движения. Камера сохраняет направление. Если клавиатура не реагирует, щёлкни внутри игрового окна.

E — подобрать предмет, I или Tab — рюкзак, ЛКМ или ПКМ по строке — действия, G — выбросить одну вещь. Предметы сохраняются до конца игровой сессии.

## Файлы

- Content/Maps/Outpost.umap — редактируемая карта. Объекты сгруппированы по папкам Outliner.
- Content/Materials — материалы окружения.
- Source/Dustfall/DustWalker — персонаж, ввод и перемещение.
- Source/Dustfall/WalkerBody — модель из простых форм, цвета и анимация шага.
- Source/Dustfall/IsoCamera — изометрическая камера.
- Source/Dustfall/DustMode — правила появления игрока.
- Source/Dustfall/Dust.cpp — регистрация игрового модуля.

- Source/Dustfall/InventoryComponent, InventoryItem и WorldItem — хранение и взаимодействие с предметами.
- Content/UI/WBP_Inventory и Source/Dustfall/InventoryView — окно инвентаря, фильтры и сортировка.

[Создание предметов, подключение контейнеров и тестирование](Inventory.md)
