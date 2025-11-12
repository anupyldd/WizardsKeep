/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

/******************************************************************************/

ShieldSpell::ShieldSpell() : visuals( null)
{
   
}

ShieldSpell::ShieldSpell(int inShieldNum, bool inIsTrigger )
   :
   shieldNum(inShieldNum),
   isTrigger(inIsTrigger), visuals( null)
{
   
}

ShieldSpell::~ShieldSpell()
{
   
}

void ShieldSpell::Set(int inShieldNum, int inPieceHealth, float inPieceDuration, bool inIsTrigger )
{
   shieldNum = inShieldNum;
   isTrigger = inIsTrigger;
   
   if(isTrigger) visuals = UID(178921870, 1219064065, 855434379, 3428602442);
   else visuals = UID(3556598672, 1131067936, 1590387360, 615422082);
   
/******************************************************************************/

   for(int i = 0; i < shieldNum; i++)
   {
      Vec dir = playerCont[0].posInFront - playerCont[0].ctrl.center();
      dir.rotateY(DegToRad(Global::OFFSETS[i]));
      dir.y = playerCont[0].pos().y;
      dir *= Vec(2, 1, 2);                         // how far from the player
      Vec sp = playerCont[0].pos() + dir;
      
      Matrix m(visuals->scale3()*0.4f, sp);
      if(Game::World.objCreate(*visuals, m, &UID(i+1, i+1))) // +1 because when i == 0, uid does not work
      {
         
         //Game.World.findObjById(UID(spellID1, spellID2));UID(spellID1, spellID2)
         if(ShieldPiece* piece = (ShieldPiece*) Game::World.findObjById(UID(i+1, i+1), OBJ_SHIELD_PIECE))
         {
            piece->Set(inPieceHealth, inPieceDuration, inIsTrigger);
            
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
}

void ShieldSpell::Update()
{
   if(shieldCont.elms() == 0) valid = false;
}

/******************************************************************************/
   void ShieldPiece::create(Object& obj)
   {
      super::create(obj);
   }
   bool ShieldPiece::update()
   {
      if(duration < 0 || health <= 0)
      {
         LogConsole(true);
         Log(S+"Shield piece destroyed\n");
         
         return false;
      }
      
      duration -= Time.d();
      
      return super::update();
   }
   void ShieldPiece::Set(int inHealth, float inDuration, bool inIsTrigger)
   {
      health    = inHealth;
      duration  = inDuration;
      
      if(inIsTrigger)
      {
         actor.trigger(true);
         actor.group(SHIELD_BEAM_TRIGGER_AG);
      }
      else
      {
         actor.group(SHIELD_AG);
      }
   }
   void ShieldPiece::UpdateHealth(int inChange)
   {
      health += inChange;
   }
/******************************************************************************/
