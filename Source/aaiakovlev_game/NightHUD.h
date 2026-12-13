#pragma once

#include "GameFramework/HUD.h"
#include "NightHUD.generated.h"

class SWidget;

UCLASS()
class AAIAKOVLEV_GAME_API ANightHUD : public AHUD
{
    GENERATED_BODY()

public:
    void ShowGameOver();
    void ShowRefillNotice();
    virtual void DrawHUD() override;

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
    void ShowPanel(bool bGameOver);
    void ClosePanel();
    TSharedPtr<SWidget> Panel;
    double RefillNoticeUntil = 0.;
    bool bCaught = false;
};
