#include "NightHUD.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "Engine/UserInterfaceSettings.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Styling/CoreStyle.h"
#include "TimerManager.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SDPIScaler.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

void ANightHUD::BeginPlay()
{
    Super::BeginPlay();
    // The local viewport and pawn are ready on the first frame after level startup.
    GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateWeakLambda(this,[this](){ ShowPanel(false); }));
}

void ANightHUD::ShowGameOver()
{
    if (bCaught) return;
    bCaught = true;
    ShowPanel(true);
}

void ANightHUD::ShowPanel(bool bGameOver)
{
    auto* PC = GetOwningPlayerController();
    auto* Viewport = GetWorld()->GetGameViewport();
    if (!PC || !PC->IsLocalController() || !Viewport || (!bGameOver && bCaught)) return;
    ClosePanel();
    const auto* White = FCoreStyle::Get().GetBrush("WhiteBrush");
    const FLinearColor Amber(.95f,.61f,.22f);
    const auto BodyFont = FCoreStyle::GetDefaultFontStyle("Regular",17);
    TSharedRef<SVerticalBox> Content = SNew(SVerticalBox);
    Content->AddSlot().AutoHeight().Padding(0,0,0,14)
    [
        SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold",32)).ColorAndOpacity(Amber)
        .Text(bGameOver ? INVTEXT("Game Over") : INVTEXT("Ночная площадка"))
    ];
    auto Line = [&](FText Text)
    {
        Content->AddSlot().AutoHeight().Padding(0,0,0,12)
        [
            SNew(STextBlock).Text(Text).Font(BodyFont).WrapTextAt(506.f)
            .ColorAndOpacity(FLinearColor(.91f,.92f,.94f))
        ];
    };
    if (bGameOver)
        Line(INVTEXT("Призрак догнал вас."));
    else
    {
        Line(INVTEXT("F открывает и закрывает фонарь. Свет выдаёт вас издалека. Держите призрака в луче, чтобы изгнать его. Он продолжит погоню."));
        Line(INVTEXT("Газа хватит на минуту. Закройте створку, чтобы сберечь запас. У костра вы в безопасности. Нажмите E рядом с огнём для заправки."));
        Line(INVTEXT("Shift включает спринт. Призрак слышит бег. Если он догонит вас, игра закончится."));
    }

    TSharedPtr<SButton> Action;
    Content->AddSlot().AutoHeight().HAlign(HAlign_Left).Padding(0,6,0,0)
    [
        SAssignNew(Action,SButton).ContentPadding(0).ButtonStyle(FCoreStyle::Get(), "NoBorder")
        .OnClicked_Lambda([Weak = TWeakObjectPtr<ANightHUD>(this), bGameOver]()
        {
            if (auto* HUD = Weak.Get())
            {
                auto* Controller = HUD->GetOwningPlayerController();
                if (bGameOver)
                    UGameplayStatics::OpenLevel(HUD,FName(*UGameplayStatics::GetCurrentLevelName(HUD)));
                else if (Controller)
                {
                    HUD->ClosePanel();
                    Controller->SetInputMode(FInputModeGameOnly());
                    Controller->SetShowMouseCursor(false);
                    Controller->SetPause(false);
                }
            }
            return FReply::Handled();
        })
        [
            SNew(SBorder).BorderImage(White).BorderBackgroundColor(Amber).Padding(FMargin(18,7))
            [
                SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold",16))
                .ColorAndOpacity(FLinearColor(.024f,.027f,.032f))
                .Text(bGameOver ? INVTEXT("Начать заново") : INVTEXT("Начать игру"))
            ]
        ]
    ];
    Panel = SNew(SBorder).BorderImage(White).BorderBackgroundColor(FLinearColor(.012f,.018f,.035f,.46f))
        .HAlign(HAlign_Center).VAlign(VAlign_Center)
        [
            SNew(SDPIScaler).DPIScale_Lambda([WeakViewport=TWeakObjectPtr<UGameViewportClient>(Viewport)]()
            {
                FVector2D Size(1280,720);
                if (WeakViewport.IsValid()) WeakViewport->GetViewportSize(Size);
                const float ViewportScale = GetDefault<UUserInterfaceSettings>()->GetDPIScaleBasedOnSize(
                    FIntPoint(FMath::RoundToInt(Size.X),FMath::RoundToInt(Size.Y)));
                const float DesiredScale = float(FMath::Min(Size.X/900.,Size.Y/640.));
                return FMath::Clamp(DesiredScale,.2f,1.6f) / FMath::Max(.1f,ViewportScale);
            })
            [
                SNew(SBorder).BorderImage(White).BorderBackgroundColor(FLinearColor(.025f,.034f,.050f))
                .Padding(FMargin(30,23))
                [ SNew(SBox).WidthOverride(506.f)[ Content ] ]
            ]
        ];
    Viewport->AddViewportWidgetContent(Panel.ToSharedRef(),100);
    PC->SetPause(true);
    PC->SetShowMouseCursor(true);
    PC->SetInputMode(FInputModeUIOnly().SetWidgetToFocus(Action));
}

void ANightHUD::ClosePanel()
{
    if (!Panel.IsValid()) return;
    if (auto* Viewport = GetWorld()->GetGameViewport())
        Viewport->RemoveViewportWidgetContent(Panel.ToSharedRef());
    Panel.Reset();
}

void ANightHUD::EndPlay(const EEndPlayReason::Type Reason)
{
    ClosePanel();
    Super::EndPlay(Reason);
}
