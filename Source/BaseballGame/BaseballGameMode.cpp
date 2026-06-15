#include "BaseballGameMode.h"
#include "BaseballPlayerState.h"
#include "BaseballPlayerController.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerState.h"
#include "TimerManager.h"

ABaseballGameMode::ABaseballGameMode()
{
    // 우리가 만든 클래스들 기본으로 설정
    PlayerStateClass = ABaseballPlayerState::StaticClass();
    PlayerControllerClass = ABaseballPlayerController::StaticClass();
}

void ABaseballGameMode::BeginPlay()
{
    Super::BeginPlay();
    GenerateRandomNumbers();
}

// ✅ 정답 생성
void ABaseballGameMode::GenerateRandomNumbers()
{
    SecretNumbers.Empty();

    while (SecretNumbers.Num() < 3)
    {
        int32 Num = FMath::RandRange(1, 9);

        // 중복 없이 추가
        if (!SecretNumbers.Contains(Num))
        {
            SecretNumbers.Add(Num);
        }
    }

    // 로그로 정답 확인 (테스트용)
    UE_LOG(LogTemp, Warning, TEXT("정답: %d %d %d"),
        SecretNumbers[0], SecretNumbers[1], SecretNumbers[2]);
}

// ✅ 유효성 검사
FString ABaseballGameMode::ValidateInput(const FString& Input)
{
    // 3자리인지 확인
    if (Input.Len() != 3)
    {
        return TEXT("3자리 숫자를 입력해주세요.");
    }

    TArray<int32> InputNums;

    for (int32 i = 0; i < 3; i++)
    {
        TCHAR Ch = Input[i];

        // 숫자인지 확인
        if (!FChar::IsDigit(Ch))
        {
            return TEXT("숫자만 입력해주세요.");
        }

        int32 Num = Ch - '0';

        // 0 입력 방지
        if (Num == 0)
        {
            return TEXT("1~9 사이의 숫자를 입력해주세요.");
        }

        // 중복 확인
        if (InputNums.Contains(Num))
        {
            return TEXT("중복되지 않은 숫자를 입력해주세요.");
        }

        InputNums.Add(Num);
    }

    return TEXT(""); // 정상
}

// ✅ 정답 비교
FString ABaseballGameMode::CheckAnswer(const FString& Input)
{
    int32 Strike = 0;
    int32 Ball = 0;

    for (int32 i = 0; i < 3; i++)
    {
        int32 InputNum = Input[i] - '0';

        for (int32 j = 0; j < 3; j++)
        {
            if (InputNum == SecretNumbers[j])
            {
                if (i == j)
                {
                    Strike++; // 자리도 같으면 스트라이크
                }
                else
                {
                    Ball++; // 숫자만 같으면 볼
                }
            }
        }
    }

    if (Strike == 0 && Ball == 0)
    {
        return TEXT("OUT");
    }

    return FString::Printf(TEXT("%dS%dB"), Strike, Ball);
}

// ✅ 플레이어 입력 처리
void ABaseballGameMode::OnPlayerInput(APlayerController* PC, const FString& Input)
{
    if (!PC) return;

    ABaseballPlayerState* PS = PC->GetPlayerState<ABaseballPlayerState>();
    if (!PS) return;

    ABaseballPlayerController* BPC = Cast<ABaseballPlayerController>(PC);
    if (!BPC) return;

    // 이미 끝난 플레이어면 무시
    if (PS->bIsFinished)
    {
        BPC->ClientReceiveMessage(TEXT("기회를 모두 사용했습니다!"));
        return;
    }

    // 유효성 검사
    FString ErrorMsg = ValidateInput(Input);
    if (!ErrorMsg.IsEmpty())
    {
        BPC->ClientReceiveMessage(ErrorMsg);
        return;
    }

    // 시도 횟수 증가
    PS->AddAttempt();

    // 정답 비교
    FString Result = CheckAnswer(Input);

    // 시도 횟수 텍스트
    FString AttemptsText = PS->GetAttemptsText();

    // 결과 메시지 전송
    FString Message = FString::Printf(TEXT("입력: %s → %s %s"),
        *Input, *Result, *AttemptsText);
    BPC->ClientReceiveMessage(Message);

    // 승리 확인
    if (Result.Equals(TEXT("3S0B")))
    {
        FString WinMsg = FString::Printf(TEXT("🎉 %s 승리!"),
            *PS->GetPlayerName());

        // 모든 클라이언트에게 승리 알림
        for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
        {
            ABaseballPlayerController* OtherBPC =
                Cast<ABaseballPlayerController>(It->Get());
            if (OtherBPC)
            {
                OtherBPC->ClientReceiveMessage(WinMsg);
                OtherBPC->ClientShowResult(WinMsg);
            }
        }

        // 5초 후 리셋
        FTimerHandle ResetTimer;
        GetWorldTimerManager().SetTimer(ResetTimer, this,
            &ABaseballGameMode::ResetGame, 5.0f, false);
        return;
    }

    // 무승부 확인
    if (AreAllPlayersFinished())
    {
        FString DrawMsg = TEXT("무승부! 아무도 정답을 맞추지 못했습니다.");

        for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
        {
            ABaseballPlayerController* OtherBPC =
                Cast<ABaseballPlayerController>(It->Get());
            if (OtherBPC)
            {
                OtherBPC->ClientReceiveMessage(DrawMsg);
                OtherBPC->ClientShowResult(DrawMsg);
            }
        }

        // 5초 후 리셋
        FTimerHandle ResetTimer;
        GetWorldTimerManager().SetTimer(ResetTimer, this,
            &ABaseballGameMode::ResetGame, 5.0f, false);
    }
}

// ✅ 모든 플레이어 끝났는지 확인
bool ABaseballGameMode::AreAllPlayersFinished()
{
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        ABaseballPlayerState* PS =
            It->Get()->GetPlayerState<ABaseballPlayerState>();
        if (PS && !PS->bIsFinished)
        {
            return false; // 아직 안 끝난 플레이어 있음
        }
    }
    return true;
}

// ✅ 게임 리셋
void ABaseballGameMode::ResetGame()
{
    // 모든 플레이어 시도 횟수 초기화
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        ABaseballPlayerState* PS =
            It->Get()->GetPlayerState<ABaseballPlayerState>();
        if (PS)
        {
            PS->ResetAttempts();
        }

        ABaseballPlayerController* BPC =
            Cast<ABaseballPlayerController>(It->Get());
        if (BPC)
        {
            BPC->ClientReceiveMessage(TEXT("--- 게임 리셋! 새 게임 시작 ---"));
        }
    }

    // 새 정답 생성
    GenerateRandomNumbers();
}