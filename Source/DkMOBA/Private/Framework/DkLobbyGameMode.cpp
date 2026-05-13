#include "Framework/DkLobbyGameMode.h"
#include "Network/DkGameSession.h"

ADkLobbyGameMode::ADkLobbyGameMode()
{
	// Preserves player controllers and their associated data during level transitions.
	/// @note In Unreal Editor, only when playing as "Standalone Game" will this setting be respected. 
	/// When playing in "New Editor Window (PIE)" or "Current Editor Window (PIE)", player controllers 
	/// will not be preserved during level transitions, even if this setting is enabled.
	bUseSeamlessTravel = true; 

	GameSessionClass = ADkGameSession::StaticClass();
}
