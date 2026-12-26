#include "WalkerBody.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

void UWalkerBody::Build(AActor* Host)
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Material(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    Base = Material.Object;
    auto Box = [&](const TCHAR* Name, USceneComponent* Parent, FVector At, FVector Size, const TCHAR* Hex) {
        auto* Part = Host->CreateDefaultSubobject<UStaticMeshComponent>(FName(Name));
        Part->SetupAttachment(Parent);
        Part->SetStaticMesh(Cube.Object);
        Part->SetRelativeLocation(At);
        Part->SetRelativeScale3D(Size/100);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetCanEverAffectNavigation(false);
        Pieces.Add(Part);
        Colors.Add(FColor::FromHex(Hex));
    };
    Box(TEXT("Coat"),this,{0,0,94},{38,48,58},TEXT("28736D"));
    Box(TEXT("Belt"),this,{0,0,74},{41,51,10},TEXT("453632"));
    Box(TEXT("Pack"),this,{-27,0,99},{21,42,49},TEXT("875532"));
    Box(TEXT("Bedroll"),this,{-28,0,126},{22,53,14},TEXT("C69B5E"));
    Box(TEXT("Hood"),this,{0,0,146},{43,47,45},TEXT("D99539"));
    Box(TEXT("Mask"),this,{21,0,145},{8,39,26},TEXT("29363A"));
    Box(TEXT("Visor"),this,{26,0,150},{4,32,8},TEXT("88D8C6"));
    Box(TEXT("Scarf"),this,{3,0,126},{53,57,15},TEXT("C64521"));
    for (int S : {-1,1})
    {
        auto Joint = [&](const TCHAR* Label, FVector At){
            auto* Pivot = Host->CreateDefaultSubobject<USceneComponent>(FName(Label));
            Pivot->SetupAttachment(this);
            Pivot->SetRelativeLocation(At);
            Joints.Add(Pivot);
            return Pivot;
        };
        auto* Hip = Joint(S<0?TEXT("LeftHip"):TEXT("RightHip"),{0,S*13.,69});
        Box(S<0?TEXT("LeftLeg"):TEXT("RightLeg"),Hip,{0,0,-29},{22,21,56},TEXT("364448"));
        Box(S<0?TEXT("LeftBoot"):TEXT("RightBoot"),Hip,{5,0,-60},{33,22,17},TEXT("302824"));
        auto* Arm = Joint(S<0?TEXT("LeftShoulder"):TEXT("RightShoulder"),{0,S*33.,115});
        Box(S<0?TEXT("LeftSleeve"):TEXT("RightSleeve"),Arm,{0,0,-18},{22,17,45},TEXT("378A80"));
        Box(S<0?TEXT("LeftGlove"):TEXT("RightGlove"),Arm,{0,0,-46},{19,16,16},TEXT("473833"));
    }
}

void UWalkerBody::ApplyPalette()
{
    for (int32 I=0; I<Pieces.Num(); ++I)
    {
        auto* M = UMaterialInstanceDynamic::Create(Base, Pieces[I]);
        M->SetVectorParameterValue(TEXT("Color"), FLinearColor::FromSRGBColor(Colors[I]));
        Pieces[I]->SetMaterial(0,M);
    }
}

void UWalkerBody::Walk(float Dt, float Speed)
{
    Weight = FMath::FInterpTo(Weight, FMath::Clamp(Speed/315.f,0.f,1.f), Dt, 12);
    Phase = FMath::Fmod(Phase + Speed*Dt*0.044f, 2*PI);
    const float Angle = 24*Weight*FMath::Sin(Phase);
    for (int I=0; I<Joints.Num(); ++I)
    {
        const float Swing = (I<2?1.f:-1.f)*(I%2?-0.72f:1.f);
        Joints[I]->SetRelativeRotation(FRotator(Angle*Swing,0,0));
    }
    SetRelativeLocation(FVector(0,0,-88+Weight*2*FMath::Abs(FMath::Sin(Phase))));
}
