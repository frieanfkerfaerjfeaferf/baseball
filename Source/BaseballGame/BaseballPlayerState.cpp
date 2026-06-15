#include "BaseballPlayerState.h"
#include "Net/UnrealNetwork.h"

ABaseballPlayerState::ABaseballPlayerState()
{
    CurrentAttempts = 0;
    MaxAttempts = 3;
    bIsFinished = false;
}

void ABaseballPlayerState::AddAttempt()
{
    CurrentAttempts++;

    // 3번 다 쓰면 끝
    if (CurrentAttempts >= MaxAttempts)
    {
        bIsFinished = true;
    }
}

void ABaseballPlayerState::ResetAttempts()
{
    CurrentAttempts = 0;
    bIsFinished = false;
}

FString ABaseballPlayerState::GetAttemptsText() const
{
    return FString::Printf(TEXT("[%d / %d]"), CurrentAttempts, MaxAttempts);
}

void ABaseballPlayerState::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ABaseballPlayerState, CurrentAttempts);
    DOREPLIFETIME(ABaseballPlayerState, MaxAttempts);
    DOREPLIFETIME(ABaseballPlayerState, bIsFinished);
}