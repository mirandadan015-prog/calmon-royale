#pragma once
#include "CoreMinimal.h"
class APlayerController;
class APlayerState;
class UStaticMesh;
class UCRFluxoPartidaComponent;
namespace CR6
{
UStaticMesh* Malha(int Fase,const FString& Nome);
void Montar(UWorld* W);
void Gatilho(APlayerState* PS,bool Aperta);
bool NomeOk(FString Nome);
void Nivel(UWorld* W,int Valor);
void Resultado(APlayerController* PC,int Lugar);
bool Telhados(APlayerController* PC,float Dt);
}
