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
void Terminal(UWorld* W);
void Estouro(UWorld* W,FVector Local);
#if WITH_EDITOR
int VerTerminal(UWorld* W,double Momento);
#endif
void Gatilho(APlayerState* PS,bool Aperta);
bool NomeOk(FString Nome);
void Nivel(UWorld* W,int Valor);
void Resultado(APlayerController* PC,int Lugar);
bool Telhados(APlayerController* PC,float Dt);
}
