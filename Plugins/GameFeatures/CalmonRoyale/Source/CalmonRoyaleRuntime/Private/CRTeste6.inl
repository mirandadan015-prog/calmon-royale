if(Rotulo==TEXT("E6_F8"))
{
    if(!F->Limite||F->Lista.Num()!=30)return true;
    FVector Base8=UCRPontos::Dados()->Origem(3);
    auto Ver8=[&](FVector De8,FVector Centro8)
    {
        P->SetActorLocation(Base8+Centro8,false,nullptr,ETeleportType::TeleportPhysics);
        if(!Olho.IsValid()){Olho=W->SpawnActor<ACameraActor>();Olho->GetCameraComponent()->SetFieldOfView(70);PC->SetViewTarget(Olho.Get());}
        Olho->SetActorLocationAndRotation(Base8+De8,(Centro8-De8).Rotation());
        CR6::Telhados(PC,.13);++Passo;Anterior=Agora;
    };
    if(!Passo){F->Limite+=180;P->SetActorHiddenInGame(true);Ver8({-46,-363,225},{-613,-672,121});CR6::VerTerminal(W,30);return true;}
    if(Desde<2.)return true;
    if(Passo==1)
    {
        if(CR6::VerTerminal(W,-1)!=112)return Fim(false,TEXT("Passageiros"));
        Foto(TEXT("Fila"));++Passo;return true;
    }
    if(Passo==2){Ver8({1084,-1530,325},{-146,-1930,155});CR6::VerTerminal(W,65);return true;}
    if(Passo==3){Foto(TEXT("Onibus"));++Passo;return true;}
    if(Passo==4)
    {
        bool Saiu6=CR6::VerTerminal(W,119)==12;
        CR6::Estouro(W,Base8);
        bool Fugiu6=CR6::VerTerminal(W,-1)==1012;
        P->SetActorLocation(FVector(0,71420,110));int Fora6=CR6::VerTerminal(W,30);
        bool Livre6=Fora6>=0&&Fora6%1000==0;
        UE_LOG(LogTemp,Display,TEXT("E6 inativos=%d onibus=%d alarme=%d"),Fora6%100,(Fora6%1000)/100,Fora6/1000);
        UE_LOG(LogTemp,Display,TEXT("E6 saida=%d fuga=%d suspendeu=%d"),Saiu6,Fugiu6,Livre6);
        return Fim(Saiu6&&Fugiu6&&Livre6,TEXT("Terminal"));
    }
    return true;
}
if(Rotulo==TEXT("E6_F7")||(Rotulo==TEXT("E6_Integrado")&&Etapa6<5))
{
    if(F->Lista.Num()!=30||!B||!H)return true;
    if(Etapa6==0&&Rotulo==TEXT("E6_Integrado"))
    {
        auto* Moda6=P->FindComponentByClass<UCRTrajes>();
        if(!Moda6||!Moda6->Perfil6||Moda6->MenuAtual!=6||!Moda6->Previa)return true;
        Moda6->Destaque=2;Moda6->Perfil6->Nome=TEXT("Calmon_06");Moda6->Jogar6();Etapa6=1;return true;
    }
    if(Etapa6<2)
    {
        if(!F->Treino6||F->Restante()>32)return true;
        if(B->Armas()<1||!Cast<ACharacter>(P)->GetCharacterMovement()->IsMovingOnGround())return Fim(false,TEXT("Entrada patio"));
        Foto(TEXT("Espera"));Etapa6=2;return true;
    }
    if(Etapa6==2&&Desde>1)
    {
        CR6::Gatilho(PC->PlayerState,true);Etapa6=3;Anterior=Agora;return true;
    }
    if(Etapa6==3&&Desde>.52)
    {
        Foto(TEXT("Tiro"));Etapa6=4;return true;
    }
    if(Etapa6==4&&Desde>1.55)
    {
        CR6::Gatilho(PC->PlayerState,false);
        int Alvos6=0,Robos6=0;
        for(auto& J6:F->Lista)if(J6.Estado&&J6.Estado->GetPawn())
        {
            if(auto* HP6=J6.Estado->GetPawn()->FindComponentByClass<ULyraHealthComponent>();HP6&&HP6->GetHealth()==HP6->GetMaxHealth())++Alvos6;
            if(auto* Ctrl6=J6.Estado->GetOwningController();Ctrl6&&J6.Estado->IsABot())
                if(auto* Bb6=Ctrl6->FindComponentByClass<UCRBolsaComponent>())Robos6+=Bb6->Disparos6;
        }
        UE_LOG(LogTemp,Display,TEXT("E6 treino tiros=%d bots=%d ilesos=%d armas=%d"),B->Disparos6,Robos6,Alvos6,B->Armas());
        if(Alvos6!=30||!B->Disparos6||!Robos6)return Fim(false,TEXT("Tiro sem dano"));
        Etapa6=5;
    }
    if(Etapa6==5&&Rotulo==TEXT("E6_F7")&&F->Fase==ECRFase::Aviao)return Fim(!F->Treino6&&!B->Armas(),TEXT("Embarque apos treino"));
    return true;
}
if(Rotulo.StartsWith(TEXT("E6_F6")))
{
    auto* Moda6=P->FindComponentByClass<UCRTrajes>();
    if(!Moda6||!Moda6->Perfil6||F->Lista.Num()<30)return true;
    if(!Passo){if(Moda6->MenuAtual!=6||!Moda6->Previa)return true;Anterior=Agora;Passo++;return true;}
    if(Desde<1.14)return true;
    if(Passo==1){Foto(TEXT("Lobby"));Moda6->Lobby6(1);Moda6->Destaque=4;Moda6->Lobby6(1);}
    if(Passo==2){Foto(TEXT("Personagens"));Moda6->Lobby6(3);Moda6->Campo6->SetText(FText::FromString(TEXT("Calmon_06")));}
    if(Passo==3){Foto(TEXT("Nome"));if(CR6::NomeOk(TEXT("Q"))||CR6::NomeOk(TEXT("porra"))||!CR6::NomeOk(TEXT("Calmon_06")))return Fim(false,TEXT("Filtro"));
        Moda6->Perfil6->Nome=TEXT("Calmon_06");Moda6->Salvar6();Moda6->Lobby6(4);}
    if(Passo==4){Foto(TEXT("Config"));Moda6->Lobby6(2);}
    if(Passo==5){Foto(TEXT("Roupas"));Moda6->Lobby6(5);}
    if(Passo==6){Foto(TEXT("Perfil"));Moda6->Jogar6();}
    if(Passo==7)
    {
        auto* Lido6=Cast<UCRPerfil6>(UGameplayStatics::LoadGameFromSlot(TEXT("CR_PerfilEnsaios6"),0));
        UE_LOG(LogTemp,Display,TEXT("E6 lobby perfil=%d id=%d nome=%d entrada=%d resolucao=%d"),!!Lido6,Moda6->Escolha,PC->PlayerState->GetPlayerName()==TEXT("Calmon_06"),Moda6->Pronto6,View->GetSizeXY().Y);
        return Fim(Lido6&&Lido6->Nome==TEXT("Calmon_06")&&PC->PlayerState->GetPlayerName()==Lido6->Nome&&Moda6->Escolha==4&&Moda6->Pronto6&&View->GetSizeXY().Y==AlturaHUD,TEXT("Lobby e perfil"));
    }
    ++Passo;return true;
}
if(Rotulo==TEXT("E6_F5"))
{
    if(F->Lista.Num()!=30||!F->Limite)return true;
    static const TCHAR* Novos[]={TEXT("Quadra"),TEXT("Parque"),TEXT("Mandacaru"),TEXT("XiqueXique"),TEXT("Cerca"),TEXT("Carro"),TEXT("Moto"),TEXT("Bicicleta"),TEXT("Banco"),TEXT("Poste"),TEXT("Placa"),TEXT("Lixeira"),TEXT("Torre"),TEXT("Cisterna"),TEXT("Feira"),TEXT("Bairro0"),TEXT("Quintal")};
    static const TCHAR* Anteriores[]={TEXT("/CalmonRoyale/Pontos/SM_H521_Quadra.SM_H521_Quadra"),TEXT("/CalmonRoyale/Pontos/SM_H86_Redonda.SM_H86_Redonda"),TEXT("/CalmonRoyale/Pontos/SM_H4_Mandacaru.SM_H4_Mandacaru"),TEXT("/CalmonRoyale/Pontos/SM_H4_XiqueXique.SM_H4_XiqueXique"),TEXT("/CalmonRoyale/Pontos/SM_MC_Cerca.SM_MC_Cerca"),TEXT("/CalmonRoyale/Kit/SM_CR_Carro.SM_CR_Carro"),TEXT("/CalmonRoyale/Kit/SM_CR_Moto.SM_CR_Moto"),TEXT("/CalmonRoyale/Kit/SM_CR_Bicicleta.SM_CR_Bicicleta"),TEXT("/CalmonRoyale/Kit/SM_CR_Banco.SM_CR_Banco"),TEXT("/CalmonRoyale/Pontos/SM_H521_Poste.SM_H521_Poste"),TEXT("/CalmonRoyale/Pontos/SM_H521_Placa.SM_H521_Placa"),TEXT("/CalmonRoyale/Pontos/SM_H86_Redonda.SM_H86_Redonda"),TEXT("/CalmonRoyale/Pontos/SM_H521_Torre.SM_H521_Torre"),TEXT("/CalmonRoyale/Pontos/SM_H521_Cisterna.SM_H521_Cisterna"),TEXT("/CalmonRoyale/Pontos/SM_H521_Feira.SM_H521_Feira"),TEXT("/CalmonRoyale/Pontos/SM_H522_HlodBaixo.SM_H522_HlodBaixo"),TEXT("/CalmonRoyale/Pontos/SM_H3_Casa0.SM_H3_Casa0")};
    static const FVector Centros[]={{0,11.6,2.6},{7,-13,1.56},{0,0,1.31},{0,0,0.84},{0,0,0.8},{0,0,0.84},{0,0,0.73},{0,0,0.54},{0,0,0.57},{0,0,4.67},{0,0,1.56},{22.25,4.05,0.69},{0,0,9},{0,0,1.3},{5,9,1.67},{0,0,2},{0,-5,1.6}};
    static const float Lente[]={5.1,14,5.6,3.4,7.4,6.6,4.7,3.46,3.65,12.6,5.52,2.8,33,8.8,8.2,17,13};
    int Numero6=Passo/4;bool Depois=(Passo%4)>1;
    if(Numero6>=UE_ARRAY_COUNT(Novos))return Desde>1?Fim(true,TEXT("Antes e depois dos objetos")):true;
    if(!Olho.IsValid())
    {
        F->Limite+=290;Olho=W->SpawnActor<ACameraActor>();PC->SetViewTarget(Olho.Get());
        Olho->GetCameraComponent()->SetFieldOfView(64);Olho->GetCameraComponent()->bConstrainAspectRatio=false;
        auto* Mostruario6=W->SpawnActor<AActor>();
        auto* Amostra=NewObject<UStaticMeshComponent>(Mostruario6,TEXT("Vitrine6"));
        Mostruario6->SetRootComponent(Amostra);Mostruario6->AddInstanceComponent(Amostra);
        Amostra->SetMobility(EComponentMobility::Movable);Amostra->SetVisibility(true);Amostra->SetHiddenInGame(false);
        Vitrine6=Amostra;
        Amostra->SetCollisionEnabled(ECollisionEnabled::NoCollision);Amostra->SetCanEverAffectNavigation(false);
        Amostra->RegisterComponent();
    }
    auto* Amostra6=Vitrine6.Get();
    if(!Amostra6)return Fim(false,TEXT("Amostra"));
    if((Passo%2)==0)
    {
        auto* M6=Depois?CR6::Malha(5,Novos[Numero6]):LoadObject<UStaticMesh>(nullptr,Anteriores[Numero6]);
        if(!M6)return Fim(false,Novos[Numero6]);
        FVector Meio6(79100,-19500,0);
        FVector O6=Centros[Numero6];FVector Foco6=Meio6+FVector(0,0,O6.Z*100);
        if(Depois&&(Numero6==1||Numero6==11||Numero6==16)){O6.X=0;O6.Y=0;}
        Amostra6->SetStaticMesh(M6);Amostra6->SetWorldLocation(Foco6-O6*100);
        if(Amostra6->GetStaticMesh()!=M6||!Amostra6->IsVisible())return Fim(false,TEXT("Mostruario"));
        double Az6=Numero6==0?-68.:Numero6==16?-76.:Numero6==5||Numero6==6?31.:67.;
        FVector Cam6=Foco6+FRotator(Numero6==1?24:9,Az6,0).Vector()*Lente[Numero6]*100.;
        Olho->SetActorLocationAndRotation(Cam6,(Foco6-Cam6).Rotation());
        ++Passo;Anterior=Agora;return true;
    }
    if(Desde>1.38)
    {
        if(!Amostra6->WasRecentlyRendered(.5f))return Fim(false,Novos[Numero6]);
        FString N6=FString::Printf(TEXT("%02d_%s"),Numero6,Depois?TEXT("Depois"):TEXT("Antes"));
        FString Arquivo=FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("CalmonRoyale_Fontes/Prints")/(Rotulo+TEXT("_")+N6+TEXT(".png")));
        FScreenshotRequest::RequestScreenshot(Arquivo,false,false,false,FIntRect(),true);
        ++Passo;Anterior=Agora;
    }
    return true;
}
if(Rotulo==TEXT("E6_F4"))
{
    if(F->Lista.Num()!=30||!F->Limite)return true;
    ACRVeiculo* Car=nullptr;ACRVeiculo* Bike=nullptr;int Frota=0;
    for(TActorIterator<ACRVeiculo> It(W);It;++It)
    {
        ++Frota;
        auto*& Escolhido=It->Moto()?Bike:Car;
        if(!Escolhido||FVector::DistSquared2D(It->GetActorLocation(),FVector(49500,39700,0))<FVector::DistSquared2D(Escolhido->GetActorLocation(),FVector(49500,39700,0)))Escolhido=*It;
    }
    if(!Passo)
    {
        if(Frota<30||!Car||!Bike)return Fim(false,TEXT("Veiculos"));
        F->Limite+=120;Anterior=Agora;++Passo;
        auto Chega=[&](ACRVeiculo* Auto6){P->SetActorLocation(Auto6->GetActorLocation()+FVector(0,205,38),false,nullptr,ETeleportType::TeleportPhysics);BaseCar=Auto6->GetActorLocation();return Auto6->Usar(CastChecked<ACharacter>(P));};
        if(!Chega(Car))return Fim(false,TEXT("Entrada carro"));
        VeicTeste=Car;BikeTeste=Bike;
        return true;
    }
    if(Passo==1||Passo==3)
    {
        auto* Auto6=Passo==1?VeicTeste.Get():BikeTeste.Get();
        if(!Auto6||!Auto6->Rodar||ACRVeiculo::Atual(P)!=Auto6)return Fim(false,TEXT("Motor"));
        Auto6->Comando(1,.03,false);
        if(Desde<3.2)return true;
        double Metros=FVector::Dist2D(BaseCar,Auto6->GetActorLocation())*.01;
        UE_LOG(LogTemp,Display,TEXT("E6 veiculo %d distancia=%.2f pos=%s"),Passo,Metros,*Auto6->GetActorLocation().ToCompactString());
        Foto(Passo==1?TEXT("Carro"):TEXT("Moto"));
        if(Metros<1||Auto6->GetActorUpVector().Z<.5)return Fim(false,TEXT("Deslocamento ou equilibrio"));
        Auto6->Comando(0,0,true);++Passo;return true;
    }
    if(Passo==2&&Desde>1.3)
    {
        if(!VeicTeste->Usar(CastChecked<ACharacter>(P)))return Fim(false,TEXT("Sair"));
        BaseCar=BikeTeste->GetActorLocation();
        P->SetActorLocation(BaseCar+FVector(0,165,38),false,nullptr,ETeleportType::TeleportPhysics);
        if(!BikeTeste->Usar(CastChecked<ACharacter>(P)))return Fim(false,TEXT("Entrar na moto"));
        ++Passo;Anterior=Agora;return true;
    }
    if(Passo==4&&Desde>1.2)
    {
        if(!BikeTeste->Usar(CastChecked<ACharacter>(P)))return Fim(false,TEXT("Sair da moto"));
        auto Centro6=VeicTeste->GetActorLocation();FVector Local6=Centro6+FVector(600,680,270);
        Olho=W->SpawnActor<ACameraActor>(Local6,(Centro6-Local6).Rotation());PC->SetViewTarget(Olho.Get());
        ++Passo;Anterior=Agora;
    }
    if(Passo==5&&Desde>1.3){VeicTeste->Ferir(600);Anterior=Agora;++Passo;}
    else if(Passo==6&&Desde>.19){Foto(TEXT("Explodindo"));++Passo;}
    else if(Passo==7&&Desde>1.7)return Fim(!VeicTeste.IsValid(),TEXT("Frota e saida"));
    return true;
}
if(Rotulo==TEXT("E6_F3"))
{
    if(F->Lista.Num()!=30||!F->Limite)return true;
    if(!Passo)
    {
        F->Limite+=100;
        P->SetActorLocation(UCRPontos::Dados()->Origem(5)+FVector(0,-1100,148),false,nullptr,ETeleportType::TeleportPhysics);
        PC->SetControlRotation(FRotator(-33,10,0));Anterior=Agora;++Passo;return true;
    }
    if(Passo==1&&Desde>2)
    {
        if(!CR6::Telhados(PC,.1f))return Fim(false,TEXT("Coreto"));
        Foto(TEXT("Coreto"));++Passo;return true;
    }
    if(Passo==2&&Desde>.7)
    {
        TSet<FString> Alvos={TEXT("Carro"),TEXT("Moto"),TEXT("Cerca"),TEXT("Mandacaru"),TEXT("Banco"),TEXT("Poste"),TEXT("XiqueXique"),TEXT("Arame")};
        for(TActorIterator<ACRBairro> It(W);It;++It)
        {
            TInlineComponentArray<UHierarchicalInstancedStaticMeshComponent*> Lista6(*It);
            for(auto* Item6:Lista6)
            {
                FString Chave6;
                GetNameSafe(Item6->GetStaticMesh()).Split(TEXT("_"),nullptr,&Chave6,ESearchCase::CaseSensitive,ESearchDir::FromEnd);
                if(!Alvos.Contains(Chave6))continue;
                FTransform Orig6;if(!Item6->GetInstanceTransform(0,Orig6,true))continue;
                FVector Centro6=Orig6.TransformPosition({0,0,42});
                bool Ok6=W->OverlapBlockingTestByChannel(Centro6,FQuat::Identity,ECC_Pawn,FCollisionShape::MakeSphere(23.f),FCollisionQueryParams(SCENE_QUERY_STAT(CRTesteParede),false,P));
                if(Ok6)Alvos.Remove(Chave6);
            }
        }
        for(auto& Falta6:Alvos)UE_LOG(LogTemp,Warning,TEXT("E6 sem contato %s"),*Falta6);
        return Fim(!Alvos.Num(),TEXT("Colisao e camera"));
    }
    return true;
}
if(Rotulo==TEXT("E6_F2"))
{
    if(!V)return true;
    if(!Passo&&V->Estado==ECRVoo::Bordo&&V->Aviao&&V->Aviao->Progresso()>.29f)
    {
        if(F->Painel)F->Painel->Marcar(FVector2D(.356,.26));
        Vida=H->GetHealth();V->ServerSalto(false);++Passo;
    }
    else if(Passo==1&&V->TempoAr>1.52f&&V->Estado==ECRVoo::Livre){Foto(TEXT("Livre"));++Passo;}
    else if(Passo==2&&V->TempoAr>3.8f&&V->Avanco>.9&&V->Estado==ECRVoo::Livre){Foto(TEXT("Mergulho"));++Passo;}
    else if(Passo==3&&V->Estado==ECRVoo::Aberto)
    {
        UE_LOG(LogTemp,Display,TEXT("E6 abertura=%.2f deriva=%.2f"),V->Altura/100,FVector::Dist2D(P->GetActorLocation(),V->Saida6)*.01);
        if(!V->bAutomatico||V->Altura>15050||V->Altura<13600)return Fim(false,TEXT("Abertura 150"));
        ++Passo;
    }
    else if(Passo==4&&V->Cobertura&&V->Inflar>.45f){Foto(TEXT("Abrindo"));++Passo;}
    else if(Passo==5&&V->Inflar>=1&&V->Curva>.9f&&Desde>1.22){Foto(TEXT("Curva"));++Passo;}
    else if(Passo==6&&V->Estado==ECRVoo::Solo){Anterior=Agora;++Passo;}
    else if(Passo==7&&Desde>.12){Foto(TEXT("Pouso"));++Passo;}
    else if(Passo==8&&Desde>1)return Fim(!V->Cobertura&&H->GetHealth()>=Vida,TEXT("Queda direcionada e pouso"));
    return true;
}
if(Rotulo==TEXT("E6_F1"))
{
    auto* Hero=Cast<ACharacter>(P);auto* Traje=P->FindComponentByClass<UCRTrajes>();
    if(!Hero||!Traje||!Traje->Modelo||F->Lista.Num()!=30||!F->Limite)return true;
    if(!Passo)
    {
        if(Traje->Novos<6)return Fim(false,TEXT("Seis corpos"));
        F->Limite+=220;
        P->SetActorEnableCollision(true);
        P->SetActorLocation(FVector(49500,38100,125),false,nullptr,ETeleportType::TeleportPhysics);
        Hero->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
        PC->SetControlRotation(FRotator(0,0,0));
        Olho=W->SpawnActor<ACameraActor>();Olho->GetCameraComponent()->SetFieldOfView(58);Olho->GetCameraComponent()->bConstrainAspectRatio=false;
        PC->SetViewTarget(Olho.Get());Traje->Selecionar(0);P->CustomTimeDilation=.55f;
        Anterior=Agora;++Passo;return true;
    }
    auto* Modelo6=Traje->Modelo.Get();
    int Caso=(Passo-1)/2;
    if(Caso>=48)return Fim(true,TEXT("6 personagens x 4 angulos e locomocao"));
    double Az=Caso<24?90*(Caso%4)+20:(Caso==28||Caso==29?123:55);
    FVector Foco=P->GetActorLocation()+FVector(0,0,Caso==25?20:3);
    FVector Cam=Foco+FRotator(7,Az,0).Vector()*(Caso>=28?293:383);
    Olho->SetActorLocationAndRotation(Cam,(Foco-Cam).Rotation());PC->SetViewTarget(Olho.Get());
    if(Passo%2)
    {
        if(Caso<24)Traje->Selecionar(Caso/4);
        if(Caso==24){Traje->Selecionar(0);P->CustomTimeDilation=.72f;}
        if(Caso==25)Hero->Crouch();
        if(Caso==26)Hero->UnCrouch();
        if(Caso==27){Hero->UnCrouch();Hero->Jump();Hero->LaunchCharacter(FVector(0,0,404),true,true);}
        if(Caso>=30)
        {
            Traje->Selecionar((Caso-30)/3);
            if(Caso==30&&!B->Guardar(FCRItem{ECRItem::Escopeta}))return Fim(false,TEXT("Escopeta"));
            int32 Slot6=(Caso-30)%3;auto* Quick6=CRBolsa::Barra(PC);
            Quick6->ProcessEvent(Quick6->FindFunctionChecked(TEXT("SetActiveSlotIndex")),&Slot6);
        }
        if(Caso==28||Caso==29)
        {
            Hero->StopJumping();
            if(!F->Loot){F->Loot=W->SpawnActor<ACRGeradorLoot>();F->Loot->Inicializar(F->Config);}
            if(!B->Guardar(FCRItem{Caso==28?ECRItem::Pistola:ECRItem::Rifle}))return Fim(false,TEXT("Equipar"));
            auto* Barra6=CRBolsa::Barra(PC);int32 S6=Caso-28;Barra6->ProcessEvent(Barra6->FindFunctionChecked(TEXT("SetActiveSlotIndex")),&S6);
        }
        ++Passo;Anterior=Agora;return true;
    }
    if(Caso==26)
    {
        auto* Locomocao=Hero->GetCharacterMovement();
        Locomocao->SetMovementMode(MOVE_Walking);Locomocao->SetComponentTickEnabled(true);
        Locomocao->RequestDirectMove(FVector(498,0,0),true);
        P->AddMovementInput(FVector::ForwardVector,1,true);
        if(Desde<.38)Locomocao->Velocity=FVector(494,0,0);
        if(Desde>.38&&P->GetActorLocation().X>49580&&P->GetVelocity().Size2D()>120){}else if(Desde<1.1)return true;
    }
    if(Desde<(Caso<24?.55:Caso==27?.44:Caso==26?.38:Caso>=30?2.66:2.35))return true;
    if(!Modelo6->Ativo6||!Modelo6->Pose->IsVisible())return Fim(false,TEXT("Camada de movimento"));
    FVector Mao6=Modelo6->Pose->GetSocketTransform(TEXT("hand_r"),RTS_Component).GetLocation();
    FVector Cab6=Modelo6->Pose->GetSocketTransform(TEXT("head"),RTS_Component).GetLocation();
    UE_LOG(LogTemp,Display,TEXT("E6 estado=%d roupa=%d cabeca=%.1f mao=%s agachado=%d velocidade=%.1f ar=%d arma=%d"),Caso,Traje->Escolha,Cab6.Z,*Mao6.ToCompactString(),Hero->bIsCrouched,P->GetVelocity().Size(),Hero->GetCharacterMovement()->IsFalling(),Modelo6->Arma6);
    if(Mao6.ContainsNaN()||Cab6.Z<48||Cab6.Z>235||(Caso==25&&!Hero->bIsCrouched)||(Caso==26&&P->GetVelocity().Size2D()<60)||(Caso==27&&!Hero->GetCharacterMovement()->IsFalling())||(Caso>=28&&!Modelo6->Arma6))return Fim(false,TEXT("Postura"));
    static const TCHAR* N6[]={TEXT("Parado"),TEXT("Agachado"),TEXT("Correndo"),TEXT("Pulo"),TEXT("Mira_Pistola"),TEXT("Mira_Fuzil")};
    if(Caso>=30)Foto(*FString::Printf(TEXT("Mao%d_Arma%d"),(Caso-30)/3,(Caso-30)%3));else Foto(Caso<24?*FString::Printf(TEXT("Corpo%d_Lado%d"),Caso/4,Caso%4):N6[Caso-24]);
    ++Passo;return true;
}
