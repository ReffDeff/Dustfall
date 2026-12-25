#include "FieldPack.h"
#include "EngineUtils.h"
#include "Engine/Canvas.h"
#include "Engine/StaticMesh.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

#include "FieldItems.h"
AFieldLoot::AFieldLoot()
{
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Anchor")));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Mesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Mat(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    Shape=Mesh.Object;
    Paint=Mat.Object;
}
void AFieldLoot::BeginPlay()
{
    Super::BeginPlay();
    Kind=FMath::Clamp(Kind,0,3);
    auto Box=[&](FVector Pos,FVector Size,const TCHAR* Color){
        auto* C=NewObject<UStaticMeshComponent>(this);
        C->SetupAttachment(RootComponent);
        C->SetStaticMesh(Shape);
        C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        C->SetRelativeLocation(Pos);
        C->SetRelativeScale3D(Size/100);
        auto* M=UMaterialInstanceDynamic::Create(Paint,C);
        M->SetVectorParameterValue(TEXT("Color"),FLinearColor::FromSRGBColor(FColor::FromHex(Color)));
        C->SetMaterial(0,M);
        C->RegisterComponent();
    };
    auto Tint=Finds[Kind].Hex;
    if(Kind==0){
        Box({0,0,14},{43,53,28},Tint);
        Box({0,0,29},{9,31,2},TEXT("FFFFFF"));
        Box({0,0,30},{30,9,2},TEXT("FFFFFF"));
    }else if(Kind==1){
        Box({0,0,20},{24,30,40},Tint);
        Box({0,0,44},{16,16,8},TEXT("F0EAD3"));
        Box({0,0,19},{25,31,11},TEXT("C9ECEB"));
    }else if(Kind==2){
        for(int I=0;I<3;I++) Box({I*4.,0,4.+I*9},{37,52,8},I==1?TEXT("525960"):Tint);
        Box({4,0,14},{50,9,28},TEXT("42464B"));
    }else{
        Box({0,0,19},{32,44,38},TEXT("303E42"));
        Box({0,0,31},{33,45,11},Tint);
        for(int S:{-1,1}) Box({0,S*13.,41},{12,10,7},Tint);
    }
}
AFieldLoot* UFieldPack::Place(int Kind,FVector Point)
{
    auto* Item=GetWorld()->SpawnActorDeferred<AFieldLoot>(AFieldLoot::StaticClass(),FTransform(Point));
    if(Item){Item->Kind=Kind;Item->FinishSpawning(FTransform(Point));}
    return Item;
}
void UFieldPack::BeginPlay()
{
    Super::BeginPlay();
    if(!GetWorld()->GetMapName().EndsWith(TEXT("Outpost"))) return;
    Place(0,{95,10,4}); Place(1,{180,175,4}); Place(2,{-155,245,4});
    Place(2,{-195,270,4}); Place(3,{392,431,4}); Place(1,{480,1040,4});
    Place(0,{375,-970,4}); Place(3,{-560,590,4});
    if(FParse::Param(FCommandLine::Get(),TEXT("InventoryTest"))){
        for(TActorIterator<AFieldLoot> It(GetWorld());It;++It)
            if(It->Kind==2){Nearby=*It;Take();}
        bool Stacked=Slots[0].Count==2;
        Drop();
        bool Dropped=Slots[0].Count==1;
        if(Nearby.IsValid()) Take();
        UE_LOG(LogTemp,Display,TEXT("PackTest stack=%d drop=%d retake=%d"),Stacked,Dropped,Slots[0].Count==2);
        Open=true;
    }
}
void UFieldPack::Take()
{
    if(!Nearby.IsValid()) return;
    int K=Nearby->Kind;
    FPackSlot* Target=nullptr;
    for(auto& S:Slots){
        if(S.Count && S.Kind==K && S.Count<Finds[K].Limit){Target=&S;break;}
        if(!S.Count && !Target) Target=&S;
    }
    Timer=1.6f;
    if(!Target){Notice=TEXT("Рюкзак полон");return;}
    Target->Kind=K;
    ++Target->Count;
    Notice=FString(TEXT("+1   "))+Finds[K].Name;
    Nearby->Destroy();
    Nearby.Reset();
}
void UFieldPack::Drop()
{
    auto& S=Slots[Cursor];
    if(!S.Count) return;
    const FVector Origin=GetOwner()->GetActorLocation();
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(GetOwner());
    for(int I=0;I<8;I++){
        FVector P=Origin+GetOwner()->GetActorForwardVector().RotateAngleAxis(45*I,FVector::UpVector)*96;
        FHitResult Hit;
        if(!GetWorld()->LineTraceSingleByChannel(Hit,P,P-FVector(0,0,150),ECC_Visibility,Params)) continue;
        P=Hit.ImpactPoint+FVector(0,0,4);
        if(FMath::Abs(P.Z-Origin.Z+88)>15 || GetWorld()->OverlapBlockingTestByChannel(P+FVector(0,0,29),FQuat::Identity,ECC_Pawn,FCollisionShape::MakeBox(FVector(28,28,26)),Params)) continue;
        bool Busy=false;
        for(TActorIterator<AFieldLoot> It(GetWorld());It;++It)
            if(FVector::Dist2D(P,It->GetActorLocation())<56) Busy=true;
        if(Busy) continue;
        if(auto* A=Place(S.Kind,P)){Nearby=A;--S.Count;Notice=TEXT("Предмет на земле");Timer=1.5f;return;}
    }
    Notice=TEXT("Нет места рядом");Timer=1.5f;
}
void UFieldPack::Update(APlayerController* PC,float Dt)
{
    Timer-=Dt;
    auto Tap=[PC](FKey Key){return PC->WasInputKeyJustPressed(Key);};
    if(Tap(EKeys::I)||Tap(EKeys::Tab)) Open=!Open;
    if(Open){
        int X=Cursor%4, Y=Cursor/4;
        X+=int(Tap(EKeys::Right)||Tap(EKeys::D))-int(Tap(EKeys::Left)||Tap(EKeys::A));
        Y+=int(Tap(EKeys::Down)||Tap(EKeys::S))-int(Tap(EKeys::Up)||Tap(EKeys::W));
        Cursor=(X+4)%4+4*((Y+3)%3);
        if(Tap(EKeys::G)) Drop();
        return;
    }
    Nearby.Reset();
    double Best=165;
    for(TActorIterator<AFieldLoot> It(GetWorld());It;++It){
        double D=FVector::Dist2D(GetOwner()->GetActorLocation(),It->GetActorLocation());
        FCollisionQueryParams Query; Query.AddIgnoredActor(GetOwner()); if(D<Best && !GetWorld()->LineTraceTestByChannel(GetOwner()->GetActorLocation(),It->GetActorLocation()+FVector(0,0,20),ECC_Visibility,Query)){Nearby=*It;Best=D;}
    }
    if(Tap(EKeys::E)) Take();
}



