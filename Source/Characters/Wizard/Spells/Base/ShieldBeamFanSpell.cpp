/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

/******************************************************************************/

const Vec distFromPlayer = Vec(3, 1, 3);

/******************************************************************************/

void ShieldBeamFanSpell::Set(int inShieldNum, int inBeamNum, int inPieceHealth, float inPieceDuration)
{
   visuals = UID(3556598672, 1131067936, 1590387360, 615422082);
   duration = inPieceDuration;
   
   
   for(int i = 0; i < inShieldNum; i++)
   {
      
      Vec dir = playerCont[0].posInFront - playerCont[0].ctrl.center();
      dir.rotateY(DegToRad(Global::OFFSETS[i]));
      dir.y  = playerCont[0].pos().y;
      dir   *= distFromPlayer;                         // how far from the player
      Vec sp = playerCont[0].pos() + dir;
      
      Matrix m(visuals->scale3()*0.4f, sp);
      if(Game::World.objCreate(*visuals, m, &UID(i+1, i+1))) // +1 because when i == 0, uid does not work
      {
         
         if(ShieldPiece* piece = (ShieldPiece*) Game::World.findObjById(UID(i+1, i+1), OBJ_SHIELD_PIECE))
         {
            piece->Set(inPieceHealth, inPieceDuration, false);
            
            LogConsole(true);
            Log(S+"Spawned and Set shield piece "+i+'\n');
         }
         else
         {
            LogConsole(true);
            Log(S+"Spawned NOT SET shield piece "+i+'\n');
         } 
      }
   }
   
   for(int i = 0; i < inBeamNum; i++)
   {
      
      beamCont.New();
      beamCont.last().Set(true, false, true, playerCont[0].ctrl.center(), ScreenToPos(Ms.pos()), 0.2f, Global::OFFSETS[i], elems);
   }
}
   
void ShieldBeamFanSpell::Update()
{
   
   if(shieldPieceCont.elms() == 0)
   {
      valid = false;
      REPA(beamCont)
      {
         beamCont[i].Delete();
      }
      
      LogConsole(true);
      Log(S+"Shield Beam Fan spell deleted\n");
   }
   
   LogConsole(true); Log(S+"Updating SBF\n");
   
   REPA(beamCont)
   {
      beamCont[i].UpdateOffset(1);
      beamCont[i].Update();
   }
}

/******************************************************************************/
    ShieldBeamFanSpell::ShieldBeamFanSpell() {};
   ShieldBeamFanSpell::~ShieldBeamFanSpell() {};
/******************************************************************************/
