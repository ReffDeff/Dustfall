#include "InventoryView.h"
#include "InventoryButton.h"
#include "Character/DustWalker.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/ScrollBox.h"
#include "Components/SizeBox.h"
#include "Engine/Texture2D.h"
#include "GameFramework/PlayerController.h"
#include "UI/MenuStackSubsystem.h"
#include "Engine/World.h"

namespace ListUI
{
const FLinearColor Mint(.29f, .86f, .68f), Soft(.54f, .69f, .73f), Base(.023f, .047f, .06f), Accent(.034f, .19f, .17f);
const TCHAR *Types[] = {TEXT("Оружие"),  TEXT("Патроны"),    TEXT("Медицина"), TEXT("Еда и вода"),
                        TEXT("Ресурсы"), TEXT("Снаряжение"), TEXT("Квесты")};
const TCHAR *Rarities[] = {TEXT("Обычный"), TEXT("Необычный"), TEXT("Редкий"), TEXT("Эпический"), TEXT("Легендарный")};

void Place(UCanvasPanel *Parent, UWidget *Child, float X, float Y, float W, float H)
{
    auto *Layout = Parent->AddChildToCanvas(Child);
    Layout->SetPosition({X, Y});
    Layout->SetSize({W, H});
}

UTextBlock *Label(UWidgetTree *Tree, const FString &Text, int Size, FLinearColor Color)
{
    auto *T = Tree->ConstructWidget<UTextBlock>();
    auto Font = T->GetFont();
    Font.Size = Size;
    T->SetFont(Font);
    T->SetColorAndOpacity(FSlateColor(Color));
    T->SetText(FText::FromString(Text));
    T->SetTextOverflowPolicy(ETextOverflowPolicy::Ellipsis);
    return T;
}

UInventoryButton *Button(UWidgetTree *Tree, TFunction<void()> Callback, bool Active)
{
    auto *B = Tree->ConstructWidget<UInventoryButton>();
    B->Click = MoveTemp(Callback);
    B->OnClicked.AddDynamic(B, &UInventoryButton::HandleClick);
    B->OnHovered.AddDynamic(B, &UInventoryButton::HandleHover);
    FButtonStyle Style = B->GetStyle();
    auto Brush = [](FLinearColor Color) {
        FSlateBrush S;
        S.DrawAs = ESlateBrushDrawType::RoundedBox;
        S.OutlineSettings = FSlateBrushOutlineSettings(6.f);
        S.TintColor = Color;
        return S;
    };
    Style.SetNormal(Brush(Active ? Accent : Base))
        .SetHovered(Brush(Accent))
        .SetPressed(Brush(Base))
        .SetNormalPadding(FMargin(0))
        .SetPressedPadding(FMargin(0));
    B->SetStyle(Style);
    return B;
}

void Command(UWidgetTree *Tree, UCanvasPanel *Panel, const FString &Text, float X, float Y, float Width,
             TFunction<void()> Callback, bool Active = false)
{
    auto *B = Button(Tree, MoveTemp(Callback), Active);
    B->AddChild(Label(Tree, Text, 11, Active ? Mint : Soft));
    Place(Panel, B, X, Y, Width, 36);
}

bool Less(const UInventoryItem &A, const UInventoryItem &B, int Sort)
{
    switch (Sort)
    {
    case 1:
        return A.ItemType < B.ItemType;
    case 2:
        return A.Rarity < B.Rarity;
    case 3:
        return A.Quantity < B.Quantity;
    case 4:
        return A.Quantity * A.Weight < B.Quantity * B.Weight;
    case 5:
        return int64(A.Quantity) * A.BasePrice < int64(B.Quantity) * B.BasePrice;
    default:
        return A.ItemName.CompareTo(B.ItemName) < 0;
    }
}
} // namespace ListUI

void UInventoryView::Open(APlayerController *PC, UInventoryComponent *Inventory, UInventoryComponent *Container)
{
    if (!IsValid(PC) || PC != GetOwningPlayer() || !IsValid(Inventory) || IsInViewport() || MenuStack.IsValid())
        return;

    auto *Stack = PC->GetWorld()->GetSubsystem<UMenuStackSubsystem>();
    if (!Stack)
        return;

    Bag = Inventory;
    Other = Container;
    ShowingOther = false;
    MenuStack = Stack;
    if (!Stack->Push(this))
        MenuStack.Reset();
}
void UInventoryView::NativeConstruct()
{
    Super::NativeConstruct();
    SetIsFocusable(true);
    if (const auto *Walker = Cast<ADustWalker>(GetOwningPlayerPawn()))
    {
        const auto Keys = Walker->GetInventoryKeys();
        if (auto *Label = Cast<UTextBlock>(GetWidgetFromName(TEXT("CloseText"))))
        {
            const FString Key = Keys.IsEmpty() ? TEXT("Esc") : Keys[0].GetDisplayName().ToString();
            Label->SetText(FText::FromString(Key + TEXT("    Закрыть")));
        }
    }
    if (auto *B = Cast<UButton>(GetWidgetFromName(TEXT("CloseButton"))))
        B->OnClicked.AddUniqueDynamic(this, &UInventoryView::ClosePack);
    if (Bag)
        Bag->OnInventoryChanged.AddUniqueDynamic(this, &UInventoryView::Refresh);
    if (Other)
        Other->OnInventoryChanged.AddUniqueDynamic(this, &UInventoryView::Refresh);
    Refresh();
}
void UInventoryView::NativeDestruct()
{
    if (Bag)
        Bag->OnInventoryChanged.RemoveDynamic(this, &UInventoryView::Refresh);
    if (Other)
        Other->OnInventoryChanged.RemoveDynamic(this, &UInventoryView::Refresh);
    LeaveMenuStack();
    Super::NativeDestruct();
}

void UInventoryView::LeaveMenuStack()
{
    if (auto *Stack = MenuStack.Get())
    {
        MenuStack.Reset();
        Stack->Pop(this);
    }
}

void UInventoryView::RemoveFromParent()
{
    Super::RemoveFromParent();
    LeaveMenuStack();
}

void UInventoryView::ClosePack()
{
    RemoveFromParent();
}

void UInventoryView::SortBy(int Column)
{
    Desc = Sort == Column && !Desc;
    Sort = Column;
    Refresh();
}
void UInventoryView::SetFilter(int Category)
{
    Filter = Category;
    Refresh();
}

void UInventoryView::Refresh()
{
    using namespace ListUI;
    auto *Panel = Cast<UCanvasPanel>(GetWidgetFromName(TEXT("ListPanel")));
    auto *Inv = Source();
    if (!Panel || !Inv)
        return;
    Panel->ClearChildren();
    Selected.Reset();
    if (auto *Cap = Cast<UTextBlock>(GetWidgetFromName(TEXT("Capacity"))))
    {
        Cap->SetJustification(ETextJustify::Right);
        Cap->SetText(
            FText::FromString(FString::Printf(TEXT("%.2f  /  %.1f кг"), Inv->GetCurrentWeight(), Inv->MaxWeight)));
    }
    Command(WidgetTree, Panel, TEXT("Все"), 0, 0, 50, [this] { SetFilter(-1); }, Filter == -1);
    float X = 54;
    const int Widths[] = {74, 76, 90, 94, 83, 106, 65};
    for (int I = 0; I < 7; ++I)
    {
        Command(WidgetTree, Panel, Types[I], X, 0, Widths[I], [this, I] { SetFilter(I); }, Filter == I);
        X += Widths[I] + 4;
    }
    const TCHAR *Titles[] = {TEXT("Название"), TEXT("Тип"), TEXT("Редкость"), TEXT("Шт."), TEXT("Кг"), TEXT("Цена")};
    const int Edges[] = {0, 189, 304, 432, 496, 576, 650};
    for (int I = 0; I < 6; ++I)
    {
        FString Title(Titles[I]);
        if (Sort == I)
            Title += Desc ? TEXT("  ↓") : TEXT("  ↑");
        Command(
            WidgetTree, Panel, Title, Edges[I], 52, Edges[I + 1] - Edges[I] - 3, [this, I] { SortBy(I); }, Sort == I);
    }
    auto *Rows = WidgetTree->ConstructWidget<UScrollBox>();
    Place(Panel, Rows, 0, 98, 668, 316);
    TArray<UInventoryItem *> VisibleItems;
    for (auto Item : Inv->GetItems())
        if (Filter < 0 || int(Item->ItemType) == Filter)
            VisibleItems.Add(Item);
    VisibleItems.StableSort([this](const UInventoryItem &A, const UInventoryItem &B) {
        return Desc ? Less(B, A, Sort) : Less(A, B, Sort);
    });
    if (VisibleItems.IsEmpty())
        Place(Panel,
              Label(WidgetTree, Filter < 0 ? TEXT("Рюкзак пуст") : TEXT("В этой категории нет предметов"), 15, Soft),
              16, 146, 610, 44);
    for (auto *Item : VisibleItems)
    {
        auto *Size = WidgetTree->ConstructWidget<USizeBox>();
        Size->SetHeightOverride(62);
        Rows->AddChild(Size);
        auto *Wrap = WidgetTree->ConstructWidget<UCanvasPanel>();
        Size->AddChild(Wrap);
        auto *Row = Button(
            WidgetTree,
            [this, Item] {
                Selected = Item;
                Actions();
            },
            false);
        Row->Hover = [this, Item] { Selected = Item; };
        Row->SetToolTipText(FText::Format(NSLOCTEXT("Inventory", "Detail", "{0}\n{1}\nЗа единицу: {2} кг  ·  цена {3}"),
                                          Item->ItemName, Item->Description, FText::AsNumber(Item->Weight),
                                          FText::AsNumber(Item->BasePrice)));
        Place(Wrap, Row, 0, 0, 648, 57);
        auto *Cell = WidgetTree->ConstructWidget<UCanvasPanel>();
        Cell->SetVisibility(ESlateVisibility::HitTestInvisible);
        Place(Wrap, Cell, 0, 0, 648, 57);
        if (Item->Icon)
        {
            auto *Pic = WidgetTree->ConstructWidget<UImage>();
            Pic->SetBrushFromTexture(Item->Icon);
            Place(Cell, Pic, 9, 7, 43, 43);
        }
        Place(Cell, Label(WidgetTree, Item->ItemName.ToString(), 13, FLinearColor::White), 60, 16, 128, 30);
        const FString Fields[] = {Types[int(Item->ItemType)], Rarities[int(Item->Rarity)],
                                  FString::FromInt(Item->Quantity),
                                  FString::Printf(TEXT("%.2f"), Item->Weight * Item->Quantity),
                                  LexToString(int64(Item->BasePrice) * Item->Quantity)};
        for (int N = 0; N < 5; ++N)
        {
            auto *T = Label(WidgetTree, Fields[N], 11, N == 2 ? Mint : Soft);
            T->SetJustification(ETextJustify::Center);
            Place(Cell, T, Edges[N + 1], 18, Edges[N + 2] - Edges[N + 1] - 3, 28);
        }
    }
    auto *Track = WidgetTree->ConstructWidget<UImage>();
    Track->SetColorAndOpacity(Base);
    Place(Panel, Track, 0, 489, 665, 5);
    auto *Bar = WidgetTree->ConstructWidget<UImage>();
    Bar->SetColorAndOpacity(Mint);
    Place(Panel, Bar, 0, 489, 665 * FMath::Clamp(Inv->GetCurrentWeight() / FMath::Max(.001f, Inv->MaxWeight), 0.f, 1.f),
          5);
    if (Other)
        Command(WidgetTree, Panel, ShowingOther ? TEXT("К рюкзаку") : TEXT("В контейнер"), 510, 430, 155, [this] {
            ShowingOther = !ShowingOther;
            SetFilter(-1);
        });
    ActionStrip = WidgetTree->ConstructWidget<UCanvasPanel>();
    Place(Panel, ActionStrip, 0, 430, 505, 40);
    Actions();
}
void UInventoryView::Actions()
{
    using namespace ListUI;
    auto *Strip = ActionStrip.Get();
    if (!Strip)
        return;
    Strip->ClearChildren();
    auto *Item = Selected.Get();
    if (!Item)
    {
        Place(Strip, Label(WidgetTree, TEXT("Вес и цена указаны за весь стак"), 11, Soft), 0, 8, 480, 26);
        return;
    }
    Place(Strip, Label(WidgetTree, Item->ItemName.ToString(), 11, Mint), 0, 8, 122, 26);
    float X = 127;
    auto Add = [&](const TCHAR *Text, int Code, float Width) {
        Command(WidgetTree, Strip, Text, X, 0, Width, [this, Code, Item] {
            Selected = Item;
            Perform(Code);
        });
        X += Width + 4;
    };
    if (Item->bCanUse && !ShowingOther)
        Add(TEXT("Использовать"), 0, 116);
    if (Item->Quantity > 1)
        Add(TEXT("Делить"), 1, 70);
    if (Item->bCanDrop && !ShowingOther)
        Add(TEXT("Выбросить"), 2, 94);
    if (Other)
        Add(TEXT("Передать"), 3, 83);
}
void UInventoryView::Perform(int Action)
{
    auto *Item = Selected.Get();
    if (!Item || !Source() || !Source()->GetItems().Contains(Item))
        return;
    bool Success = false;
    switch (Action)
    {
    case 0:
        Success = Source()->UseItem(Item);
        break;
    case 1:
        Success = Source()->SplitStack(Item, Item->Quantity / 2);
        break;
    case 2:
        Success = !ShowingOther && Source()->DropItem(Item);
        break;
    case 3:
        Success = Source()->TransferItem(Item, ShowingOther ? Bag.Get() : Other.Get());
        break;
    }
    if (auto *Hint = Cast<UTextBlock>(GetWidgetFromName(TEXT("Hint"))))
        Hint->SetText(
            FText::FromString(Success ? TEXT("ПКМ   Действия     ·     G   Выбросить") : TEXT("Действие недоступно")));
}
FReply UInventoryView::NativeOnPreviewKeyDown(const FGeometry &G, const FKeyEvent &E)
{
    auto K = E.GetKey();
    // UI-only mode sends keyboard events to Slate while gameplay input is paused.
    const auto *Walker = Cast<ADustWalker>(GetOwningPlayerPawn());
    if (K == EKeys::Escape || (Walker && Walker->GetInventoryKeys().Contains(K)))
    {
        if (!E.IsRepeat())
            ClosePack();
        return FReply::Handled();
    }
    if (K == EKeys::G)
    {
        if (!E.IsRepeat())
            Perform(2);
        return FReply::Handled();
    }
    return Super::NativeOnPreviewKeyDown(G, E);
}
FReply UInventoryView::NativeOnPreviewMouseButtonDown(const FGeometry &G, const FPointerEvent &E)
{
    if (E.GetEffectingButton() == EKeys::RightMouseButton && Selected.IsValid())
    {
        Actions();
        return FReply::Handled();
    }
    return Super::NativeOnPreviewMouseButtonDown(G, E);
}
