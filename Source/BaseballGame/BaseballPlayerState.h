#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "BaseballPlayerState.generated.h"

UCLASS()
class BASEBALLGAME_API ABaseballPlayerState : public APlayerState
{
    GENERATED_BODY()

public:
    ABaseballPlayerState();

    // 현재 시도 횟수
    UPROPERTY(Replicated)
    int32 CurrentAttempts;

    // 최대 시도 횟수 (3번)
    UPROPERTY(Replicated)
    int32 MaxAttempts;

    // 이 플레이어가 게임 끝났는지 (3번 다 씀 or 승리)
    UPROPERTY(Replicated)
    bool bIsFinished;

    // 시도 횟수 1 증가
    void AddAttempt();

    // 시도 횟수 초기화
    void ResetAttempts();

    // 남은 기회 텍스트 반환 (예: "1/3")
    FString GetAttemptsText() const;

    // 복제 설정
    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};