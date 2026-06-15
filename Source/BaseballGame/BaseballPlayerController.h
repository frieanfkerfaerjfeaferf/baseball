#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BaseballPlayerController.generated.h"

UCLASS()
class BASEBALLGAME_API ABaseballPlayerController : public APlayerController
{
    GENERATED_BODY()

public:

    // 클라이언트에서 숫자 입력 → 서버로 전송
    UFUNCTION(Server, Reliable, BlueprintCallable)
    void ServerSendInput(const FString& Input);

    // 서버 → 클라이언트 메시지 전송
    UFUNCTION(Client, Reliable)
    void ClientReceiveMessage(const FString& Message);

    // 서버 → 클라이언트 결과 위젯 표시
    UFUNCTION(Client, Reliable)
    void ClientShowResult(const FString& ResultText);
};