# Dustfall | Тестовая локация

Unreal Engine 5.8.4, Windows x64, C++.

Для сборки нужны Visual Studio с C++ для игр, Windows SDK и Git LFS. Выполни git lfs pull в папке клона. Открой Dustfall.uproject, подтверди сборку модуля и нажми Play. Если при восстановлении сессии открылась другая карта, выбери Content → Maps → Outpost. Выдели Traveler в Outliner и нажми F, чтобы приблизиться к нему в редакторе.

WASD — ходьба. Удержание Shift — бег без расхода выносливости. Колесо мыши — масштаб. Персонаж поворачивается в сторону движения. Камера сохраняет направление. Если клавиатура не реагирует, щёлкни внутри игрового окна.

E — подобрать предмет, I или Tab — рюкзак, ЛКМ или ПКМ по строке — действия, G — выбросить одну вещь. Предметы сохраняются до конца игровой сессии.

Привязки игрового управления редактируются в [Content/Input](Content/Input) через IMC_Player. Для рюкзака действуют те же клавиши открытия и закрытия. Esc также закрывает окно.

## Файлы

- Content/Maps/Outpost.umap — редактируемая карта. Объекты сгруппированы по папкам Outliner.
- Content/Materials — материалы окружения.
- Content/UI/WBP_Inventory — редактируемое окно инвентаря.

## Исходный код

В [Source/Dustfall](Source/Dustfall) лежат файлы игрового модуля Dust.cpp и Dustfall.Build.cs. Классы сгруппированы по назначению.

| Папка | Содержимое |
| --- | --- |
| [Game](Source/Dustfall/Game) | DustMode — правила игры и появление персонажа |
| [Character](Source/Dustfall/Character) | DustWalker и WalkerBody — управление, движение и модель персонажа |
| [Camera](Source/Dustfall/Camera) | IsoCamera — изометрическая камера |
| [Stats](Source/Dustfall/Stats) | StatsComponent — здоровье, выносливость и броня |
| [Interaction](Source/Dustfall/Interaction) | Interactable — общий интерфейс взаимодействия |
| [Inventory](Source/Dustfall/Inventory) | InventoryItem, InventoryComponent, WorldItem, ItemDatabase и InventorySaveGame |
| [Inventory/UI](Source/Dustfall/Inventory/UI) | InventoryView, InventoryButton и InventoryTemplate — список предметов и шаблон окна |
| [UI](Source/Dustfall/UI) | FieldHUD — подсказки и индикаторы игрового мира |
| [Tests](Source/Dustfall/Tests) | InventoryTest и StatsComponentTest — проверки инвентаря и характеристик |

[Создание предметов, подключение контейнеров и тестирование](Inventory.md)

### Dustfall Narrative

[Плагин проекта](Plugins/DustfallNarrative/DustfallNarrative.uplugin) включён в Dustfall.uproject. В редакторе его можно найти через **Edit → Plugins → Dustfall Narrative**.

- [DustfallNarrativeRuntime](Plugins/DustfallNarrative/Source/DustfallNarrativeRuntime) — модуль для игры и редактора.
- [DustfallNarrativeEditor](Plugins/DustfallNarrative/Source/DustfallNarrativeEditor) — модуль только для редактора.

Сейчас оба модуля регистрируются и пишут сообщение о запуске в Output Log. Диалоги, квесты и редактор графов пока не реализованы.
