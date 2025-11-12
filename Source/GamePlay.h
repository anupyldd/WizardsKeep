/******************************************************************************/
extern State GamePlay;
namespace GamePlayNS
{
   extern GAMEPLAY_STATE state ;
} // namespace GamePlayNS
/******************************************************************************/
bool GameInit();
bool GameUpdate();
void GameRender();
void GameDraw();
void GameShut();
namespace GamePlayNS
{
   void Pause();
   void Unpause();
} // namespace GamePlayNS
/******************************************************************************/
