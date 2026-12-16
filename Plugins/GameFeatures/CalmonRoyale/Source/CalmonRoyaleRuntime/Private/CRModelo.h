#pragma once
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace CRModelo
{
static void Pintar(UStaticMeshComponent* P,int32 Indice=-1)
{
    auto* M=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if(!M || !P->GetStaticMesh())return;
    const FColor C[]={FColor(239,234,220),FColor(4,88,70),FColor(255,182,19),FColor(16,37,54),FColor(57,67,75),FColor(201,49,32),FColor(33,147,109)};
    for(int I=0;I<7;I++)
    {
        const FName Nome(*FString::Printf(TEXT("Cor_%d"),I));
        const int Slot=P->GetStaticMesh()->GetMaterialIndex(Nome);
        if(Slot==INDEX_NONE)continue;
        auto* Mat=UMaterialInstanceDynamic::Create(M,P);
        Mat->SetVectorParameterValue(TEXT("Color"),I==6 && Indice>=0 ? FLinearColor::MakeFromHSV8(uint8(Indice*97),208,238):FLinearColor::FromSRGBColor(C[I]));
        P->SetMaterial(Slot,Mat);
    }
}
}
