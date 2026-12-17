#pragma once
#include "CoreMinimal.h"
class APlayerController;
class UStaticMesh;
class UCRFluxoPartidaComponent;
namespace CR6
{
UStaticMesh* Malha(int Fase,const FString& Nome);
void Montar(UWorld* W);
bool Telhados(APlayerController* PC,float Dt);
}
