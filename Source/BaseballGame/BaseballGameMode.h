#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BaseballGameMode.generated.h"

UCLASS()
class BASEBALLGAME_API ABaseballGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ABaseballGameMode();

    virtual void BeginPlay() override;

    // 정답 숫자 3개 생성 (서버에서만 실행)
    void GenerateRandomNumbers();

    // 입력값 유효성 검사
    // 반환값: "" 이면 정상, 문자열이면 오류 메시지
    FString ValidateInput(const FString& Input);

    // 정답 비교 함수
    // 반환값: "2S1B", "OUT" 같은 결과 문자열
    FString CheckAnswer(const FString& Input);

    // 플레이어가 숫자 입력했을 때 호출
    void OnPlayerInput(APlayerController* PC, const FString& Input);

    // 모든 플레이어 끝났는지 확인 (무승부 판정용)
    bool AreAllPlayersFinished();

    // 게임 리셋
    void ResetGame();

private:
    // 정답 숫자 3개 보관
    TArray<int32> SecretNumbers;
};
