#include "InventoryView.h"
#if WITH_EDITOR
#include "WidgetBlueprint.h"
#include "Blueprint/WidgetBlueprintGeneratedClass.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/ScaleBox.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/BackgroundBlur.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/SavePackage.h"
#endif

bool UInventoryView::BuildTemplate()
{
#if WITH_EDITOR
    const FString Path = TEXT("/Game/UI/WBP_Inventory");
    if (FPackageName::DoesPackageExist(Path))
        return false;
    UPackage *Package = CreatePackage(*Path);
    auto *BP = CastChecked<UWidgetBlueprint>(FKismetEditorUtilities::CreateBlueprint(
        StaticClass(), Package, TEXT("WBP_Inventory"), BPTYPE_Normal, UWidgetBlueprint::StaticClass(),
        UWidgetBlueprintGeneratedClass::StaticClass()));
    UWidgetTree *Tree = BP->WidgetTree;
    auto *Root = Tree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("Backdrop"));
    Tree->RootWidget = Root;
    auto Fill = [&](UWidget *W) {
        auto *Placement = Root->AddChildToCanvas(W);
        Placement->SetAnchors(FAnchors(0, 0, 1, 1));
        Placement->SetOffsets(FMargin(0));
    };
    auto *Shade = Tree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("DimWorld"));
    Shade->SetColorAndOpacity({.006f, .018f, .027f, .35f});
    Fill(Shade);
    auto *Scale = Tree->ConstructWidget<UScaleBox>(UScaleBox::StaticClass(), TEXT("FitScreen"));
    Scale->SetStretch(EStretch::ScaleToFit);
    Scale->SetStretchDirection(EStretchDirection::DownOnly);
    Fill(Scale);
    auto *Size = Tree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("PanelSize"));
    Size->SetWidthOverride(800);
    Size->SetHeightOverride(716);
    Scale->AddChild(Size);
    auto *Panel = Tree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("Panel"));
    Size->AddChild(Panel);
    auto Put = [&](UWidget *W, float X, float Y, float A, float B) {
        auto *Placement = Panel->AddChildToCanvas(W);
        Placement->SetPosition({X, Y});
        Placement->SetSize({A, B});
    };
    auto *Blur = Tree->ConstructWidget<UBackgroundBlur>(UBackgroundBlur::StaticClass(), TEXT("Glass"));
    Blur->SetBlurStrength(7);
    Blur->SetCornerRadius(FVector4(22, 22, 22, 22));
    Put(Blur, 32, 25, 736, 666);
    auto *Plate = Tree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("Tint"));
    FSlateBrush Brush;
    Brush.DrawAs = ESlateBrushDrawType::RoundedBox;
    Brush.OutlineSettings = FSlateBrushOutlineSettings(22.f, FLinearColor(1, 1, 1, .22f), 1.f);
    Plate->SetBrush(Brush);
    Plate->SetColorAndOpacity({.008f, .021f, .031f, .86f});
    Put(Plate, 32, 25, 736, 666);
    auto Label = [&](const TCHAR *Id, const TCHAR *Value, int Pt, FLinearColor Color) {
        auto *W = Tree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), FName(Id));
        W->SetText(FText::FromString(Value));
        auto Font = W->GetFont();
        Font.Size = Pt;
        W->SetFont(Font);
        W->SetColorAndOpacity(FSlateColor(Color));
        return W;
    };
    FLinearColor Mint(.29f, .86f, .68f), Soft(.65f, .77f, .8f);
    Put(Label(TEXT("PauseLabel"), TEXT("II    ИГРА НА ПАУЗЕ"), 11, Mint), 65, 52, 300, 25);
    Put(Label(TEXT("PackTitle"), TEXT("Инвентарь"), 26, FLinearColor::White), 64, 75, 310, 50);
    Put(Label(TEXT("Capacity"), TEXT("0 / 50 кг"), 14, Soft), 492, 82, 250, 40);
    auto *Grid = Tree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("ListPanel"));
    Put(Grid, 66, 133, 668, 500);
    Put(Label(TEXT("Hint"), TEXT("ПКМ   Действия     ·     G   Выбросить"), 12, Soft), 66, 646, 507, 32);
    auto *Close = Tree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("CloseButton"));
    Close->SetBackgroundColor({.055f, .11f, .14f, 1});
    Close->AddChild(Label(TEXT("CloseText"), TEXT("I    Закрыть"), 12, FLinearColor::White));
    Put(Close, 597, 637, 137, 39);
    FKismetEditorUtilities::CompileBlueprint(BP);
    FAssetRegistryModule::AssetCreated(BP);
    FSavePackageArgs Args;
    Args.TopLevelFlags = RF_Public | RF_Standalone;
    return UPackage::SavePackage(
        Package, BP, *FPackageName::LongPackageNameToFilename(Path, FPackageName::GetAssetPackageExtension()), Args);
#else
    return false;
#endif
}
