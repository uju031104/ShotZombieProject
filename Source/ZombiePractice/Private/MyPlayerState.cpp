#include "MyPlayerState.h"

AMyPlayerState::AMyPlayerState()
{
}

void AMyPlayerState::SetPartyID(int32 NewPartyID) 
{ 
	PartyID = NewPartyID;
}

int32 AMyPlayerState::GetPartyID() const 
{ 
	return PartyID; 
}