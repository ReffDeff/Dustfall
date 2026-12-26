# Dustfall | Тестовая локация

Unreal Engine 5.8.4, Windows x64, C++.

Для сборки нужны Visual Studio с C++ для игр, Windows SDK и Git LFS. Выполни git lfs pull в папке клона. Открой Dustfall.uproject, подтверди сборку модуля и нажми Play. Если при восстановлении сессии открылась другая карта, выбери Content → Maps → Outpost. Выдели Traveler в Outliner и нажми F, чтобы приблизиться к нему в редакторе.

WASD — ходьба. Удержание Shift — бег без расхода выносливости. Колесо мыши — масштаб. Персонаж поворачивается в сторону движения. Камера сохраняет направление. Если клавиатура не реагирует, щёлкни внутри игрового окна.

E — подобрать предмет, I или Tab — рюкзак, ЛКМ или ПКМ по строке — действия, G — выбросить одну вещь. Предметы сохраняются до конца игровой сессии.

Привязки игрового управления редактируются в [Content/Input](Content/Input) через IMC_Player. Для рюкзака действуют те же клавиши открытия и закрытия. Esc также закрывает окно.

## Персонаж

Модель SK_Survivor, скелет из 26 костей и материал лежат в [Content/Characters/Survivor](Content/Characters/Survivor). Исходная сцена Blender 4.5, FBX и палитра для повторного импорта лежат в [Art/Characters/Survivor](Art/Characters/Survivor). В Blender выдели Armature и открой Action Editor, чтобы выбрать клип.

- В Animations/BS_Locomotion скорость задана в процентах от скорости бега. A_Idle соответствует 0, A_Walk — 66,67 (315 см/с), A_Run — 100 (472,5 см/с). Перемещением управляет CharacterMovement.
- При нажатии E персонаж поворачивается к предмету, при необходимости делает короткий шаг и проигрывает A_Pickup. На это время движение и повторный подбор блокируются. В момент PickupContact через 13/30 секунды проверяются доступность предмета и расстояние, затем вызывается обычное взаимодействие. Если меняешь клип подбора, поставь Anim Notify Pickup Contact там, где рука касается предмета.
- Для другой модели на том же скелете можно оставить клипы. При другой иерархии костей настрой IK Rig и IK Retargeter и проверь положение стоп и кисти после переноса.

Для проверки запусти UnrealEditor-Cmd.exe с путём к Dustfall.uproject и параметрами `-game -PlayerInputTest -benchmark -fps=30 -seconds=8`. В Saved/Logs/Dustfall.log ожидается `PlayerInputTest: Passed=1`. Параметр `-RigPreview` добавляет четыре снимка в Saved/Screenshots/WindowsEditor.

## Файлы

- Content/Maps/Outpost.umap — редактируемая карта. Объекты сгруппированы по папкам Outliner.
- Content/Materials — материалы окружения.
- Content/UI/WBP_Inventory — редактируемое окно инвентаря.

## Исходный код

В [Source/Dustfall](Source/Dustfall) лежат файлы игрового модуля Dust.cpp и Dustfall.Build.cs. Классы сгруппированы по назначению.

| Папка | Содержимое |
| --- | --- |
| [Game](Source/Dustfall/Game) | DustMode — правила игры и появление персонажа |
| [Character](Source/Dustfall/Character) | DustWalker, WalkerBody и AnimNotify_PickupContact — управление, анимации и момент подбора |
| [Camera](Source/Dustfall/Camera) | IsoCamera — изометрическая камера |
| [Stats](Source/Dustfall/Stats) | StatsComponent — здоровье, выносливость и броня |
| [Interaction](Source/Dustfall/Interaction) | Interactable — общий интерфейс взаимодействия |
| [Inventory](Source/Dustfall/Inventory) | InventoryItem, InventoryComponent, WorldItem, ItemDatabase и InventorySaveGame |
| [Inventory/UI](Source/Dustfall/Inventory/UI) | InventoryView, InventoryButton и InventoryTemplate — список предметов и шаблон окна |
| [UI](Source/Dustfall/UI) | FieldHUD — подсказки и индикаторы, MenuStackSubsystem — окна, фокус и пауза |
| [Tests](Source/Dustfall/Tests) | PlayerInputTest, InventoryTest и StatsComponentTest — управление, анимации, инвентарь и характеристики |

[Создание предметов, подключение контейнеров и тестирование](Inventory.md)

### Dustfall Narrative

[Плагин проекта](Plugins/DustfallNarrative/DustfallNarrative.uplugin) включён в Dustfall.uproject. В редакторе его можно найти через **Edit → Plugins → Dustfall Narrative**.

- [DustfallNarrativeRuntime](Plugins/DustfallNarrative/Source/DustfallNarrativeRuntime) — модуль для игры и редактора.
- [DustfallNarrativeEditor](Plugins/DustfallNarrative/Source/DustfallNarrativeEditor) — модуль только для редактора.

Сейчас оба модуля регистрируются и пишут сообщение о запуске в Output Log. Диалоги, квесты и редактор графов пока не реализованы.
