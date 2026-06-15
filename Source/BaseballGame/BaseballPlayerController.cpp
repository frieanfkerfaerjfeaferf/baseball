#include "BaseballPlayerController.h"
#include "BaseballGameMode.h"

// 클라이언트에서 입력 → 서버로 전달
void ABaseballPlayerController::ServerSendInput_Implementation(const FString& Input)
{
    // GameMode 에서 처리
    ABaseballGameMode* GM = GetWorld()->GetAuthGameMode<ABaseballGameMode>();
    if (GM)
    {
        GM->OnPlayerInput(this, Input);
    }
}

// 서버 → 클라이언트 메시지 출력
void ABaseballPlayerController::ClientReceiveMessage_Implementation(const FString& Message)
{
    // 로그로 출력 (나중에 UI 연결 가능)
    UE_LOG(LogTemp, Warning, TEXT("[메시지] %s"), *Message);

    // 화면에도 출력
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, Message);
    }
}

// 서버 → 클라이언트 결과 위젯 표시
void ABaseballPlayerController::ClientShowResult_Implementation(const FString& ResultText)
{
    UE_LOG(LogTemp, Warning, TEXT("[결과] %s"), *ResultText);

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Green, ResultText);
    }
}
