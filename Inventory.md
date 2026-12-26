# Инвентарь Dustfall

## Новый предмет
1. Создай Blueprint на основе InventoryItem в Content/Inventory/Items. Можно дублировать BP_Water.
2. В Class Defaults укажи уникальный ItemID (например, filter_001). Оставляй этот ID неизменным после выпуска сохранений. Заполни ItemName, ItemType, Description, Icon, StaticMesh, Weight в кг за штуку, BasePrice за штуку, MaxStackSize, Rarity и флаги действий. Модель должна иметь точку привязки у основания.
3. Для расходника включи Can Use и Consume On Use. В Overrides реализуй CanUse для проверки условий и OnUse для эффекта. Верни true только при успехе. Компонент сам спишет одну единицу. Без переопределения эффектом будет только расходование.
4. Добавь класс в Definitions у Content/Inventory/DA_ItemDatabase. ID читается из класса. Неизвестный или повторяющийся ID блокирует восстановление.
5. Перетащи BP_WorldItem на уровень, выбери Item Class и Quantity. Положение и поворот задаются на карте. Нажми Play и подойди к предмету.

## Контейнеры
Добавь Inventory Component через Add Component на нужный Actor. В Details настрой Max Weight и Starting Items. Каждая запись задаёт класс и количество. При перегрузе запись пропускается целиком с предупреждением в логе.

Для интерактивного сундука добавь интерфейс Interactable в Class Settings. В CanInteract верни доступность, в GetInteractionText задай подсказку. В Interact получи InventoryComponent игрока через Get Component By Class у User. Создай WBP_Inventory через Create Widget с контроллером игрока и вызови Open, передав контроллер, инвентарь игрока и компонент сундука как Container. Верни true. В открытом окне можно переключаться между владельцами и передавать по одной единице.

## События и данные
- OnPickup вызывается только при подборе из мира. OnAddedToInventory и OnRemovedFromInventory получают изменение количества для каждого затронутого стака.
- OnInventoryChanged обновляет интерфейс. Не меняй те же инвентари из синхронных обработчиков операций, они защищены от повторного входа.
- Стак содержит один класс и количество. При переносе копируются тип и количество. Индивидуальные модификации экземпляра не предусмотрены.
- Для сохранения создай InventorySaveGame через Create Save Game Object. Заполни Records результатом MakeSnapshot, вызови Save Game To Slot. Для загрузки передай Records из Load Game From Slot и каталог в RestoreSnapshot. Если вернётся false, прежний инвентарь останется на месте. Состояние карты и автоматическое сохранение не входят в этот снимок.
- Дизайн окна находится в Content/UI/WBP_Inventory. Оставь имена ListPanel, Capacity, Hint, CloseButton. Строки и фильтры создаёт [InventoryView.cpp](Source/Dustfall/Inventory/UI/InventoryView.cpp). Подсказка появляется при наведении. ЛКМ или ПКМ открывает действия под списком. G выбрасывает одну единицу. I, Tab или Esc закрывают окно.

## Проверка
Запусти UnrealEditor с Dustfall.uproject и параметрами -game -InventoryTest -dx11. В отдельной игровой сессии проверка использует тестовые предметы Outpost и пишет строки ListTest в Saved/Logs/Dustfall.log. Изменения теста не сохраняются на карте.
