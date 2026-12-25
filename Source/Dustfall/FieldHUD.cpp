#include "FieldPack.h"
#include "Engine/Canvas.h"
#include "GameFramework/PlayerController.h"
#include "EngineUtils.h"
#include "FieldItems.h"

void AFieldHUD::DrawHUD()
{
    Super::DrawHUD();
    if(!Canvas||!GetOwningPawn()) return;
    auto* Bag=GetOwningPawn()->FindComponentByClass<UFieldPack>();
    if(!Bag) return;
    float W=Canvas->SizeX,H=Canvas->SizeY;
    float Z=FMath::Min(1.3f,FMath::Min(W/740,H/540));
    FLinearColor Ink(.009f,.018f,.023f,.96f),Paper(.94f,.91f,.8f),Gold(1,.51f,.12f),Muted(.45f,.61f,.59f);
    int Used=0;
    for(auto& S:Bag->Slots) Used+=S.Count>0;
    if(!Bag->Open){
        for(TActorIterator<AFieldLoot> It(GetWorld());It;++It){
            FVector P=Project(It->GetActorLocation()+FVector(0,0,72));
            DrawRect(Ink,P.X-5,P.Y-5,10,10);
            DrawRect(Gold,P.X-3,P.Y-3,6,6);
        }
        DrawRect(Ink,18,H-60,206,42);
        DrawText(FString::Printf(TEXT("[I]   Рюкзак      %d / 12"),Used),Paper,32,H-50,nullptr,1.25f);
        if(Bag->Nearby.IsValid()){
            DrawRect(Ink,W/2-118,H*.65f,236,40);
            DrawText(FString(TEXT("[E]   Взять   "))+Finds[Bag->Nearby->Kind].Name,Gold,W/2-104,H*.65f+9,nullptr,1.25f);
        }
    }else{
        float L=(W-628*Z)/2,T=(H-476*Z)/2;
        auto Box=[&](float X,float Y,float A,float B,FLinearColor C){DrawRect(C,L+X*Z,T+Y*Z,A*Z,B*Z);};
        auto Label=[&](FString V,float X,float Y,FLinearColor C,float Size=1.1f){DrawText(V,C,L+X*Z,T+Y*Z,nullptr,Z*Size);};
        DrawRect({0,0,0,.44f},0,0,W,H);
        Box(0,0,628,476,Ink);Box(0,0,628,3,Gold);
        Label(TEXT("РЮКЗАК"),24,17,Paper,1.85f);
        Label(FString::Printf(TEXT("%02d / 12    ЯЧЕЕК"),Used),476,25,Gold);
        for(int I=0;I<12;I++){
            float X=24+146*(I%4),Y=68+92*(I/4);
            auto& S=Bag->Slots[I];
            Box(X,Y,140,86,I==Bag->Cursor?Gold:FLinearColor(.06f,.1f,.11f));
            Box(X+2,Y+2,136,82,{.021f,.043f,.05f});
            if(!S.Count){Label(FString::Printf(TEXT("%02d"),I+1),X+10,Y+8,Muted,.9f);continue;}
            auto& Item=Finds[S.Kind];
            auto C=FLinearColor::FromSRGBColor(FColor::FromHex(Item.Hex));
            Box(X+13,Y+17,37,26,C);
            if(S.Kind==0){Box(X+28,Y+20,7,20,Paper);Box(X+21,Y+27,21,6,Paper);}
            if(S.Kind==1){Box(X+24,Y+10,15,7,Paper);Box(X+13,Y+27,37,6,Paper);}
            if(S.Kind==2){Box(X+13,Y+28,37,5,Ink);Box(X+27,Y+17,7,26,Muted);}
            if(S.Kind==3){Box(X+18,Y+11,7,6,Paper);Box(X+38,Y+11,7,6,Paper);}
            Label(FString::Printf(TEXT("× %d"),S.Count),X+94,Y+17,Paper);
            Label(Item.Name,X+12,Y+54,Paper);
        }
        auto& S=Bag->Slots[Bag->Cursor];
        Label(S.Count?Finds[S.Kind].Name:TEXT("Свободная ячейка"),25,355,Gold,1.35f);
        if(S.Count)Label(FString::Printf(TEXT("%s    ·    %d / %d"),Finds[S.Kind].Detail,S.Count,Finds[S.Kind].Limit),25,385,Paper);
        Box(24,417,578,1,Muted);
        Label(TEXT("WASD   Выбор           G   Выбросить один           I   Закрыть"),25,434,Muted);
    }
    if(Bag->Timer>0){DrawRect(Ink,W/2-112,12,224,35);DrawText(Bag->Notice,Gold,W/2-97,19,nullptr,1.2f);}
}
