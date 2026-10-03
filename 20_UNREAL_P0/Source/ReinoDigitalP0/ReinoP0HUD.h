#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "ReinoP0HUD.generated.h"

UCLASS()
class REINODIGITALP0_API AReinoP0HUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};
