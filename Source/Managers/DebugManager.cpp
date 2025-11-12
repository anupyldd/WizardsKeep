/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/
// FOR VARIOUS DEBUG FUNCTIONS


namespace Debug
{
   
/******************************************************************************/
   // GENERAL
/******************************************************************************/
   
   void DrawFPS()
   {
      D.text(Vec2(1, 0.8f), S+Time.fps()+" fps");
   }
   
   void DrawControlScheme()
   {
      Str scheme;
      switch(GeneralSettingsMenu::ctrlScheme)
      {
         case Click:
            scheme = "Click";
         break;
         
         case TwinStick:
            scheme = "Twin-Stick";
         break;
      }
      D.text(Vec2(-0.9f, 0.9f), S+"Control scheme: "+scheme);
   }
   
   void DrawSpellElemHints()
   {
      D.text(Vec2(0, 0.6f), S+"Water - u, Fire - i, Ground - o, Energy - p");
      D.text(Vec2(0, 0.5f), S+"Shield - j, Beam - k, Fan - l");
   }
   
   void DrawMouseDir()
   {
      if(!playerCont.elms()) return;
      
      Ball(0.2f, playerCont[0].mouseDir).draw(BLACK, true);
      Ball(0.2f, playerCont[0].posInFront).draw(BLACK, true);
   }
   
   
/******************************************************************************/
   // WIZARD
/******************************************************************************/
   
   void DrawWizardInfo()
   {
      if(!playerCont.elms()) return;
      
      D.text(-0.3f, -0.5f, S+"pos "+playerCont[0].pos()+" angleX"+playerCont[0].angle.x);
      D.text(-0.3f, -0.9f, S+"spellcont "+playerCont[0].projSpellCont.elms());
      D.text(-0.3f, -0.7f, S+"spellActive  "+SpellManager::spellActive);
      
      D.clearDepth();
      SetMatrix();    
      //playerCont[0].skel.draw(RED);
      
      Ball(0.5f, playerCont[0].ctrl.center()).draw(YELLOW, false, 8);
      Ball(0.2f, playerCont[0].posInFront).draw(CYAN, false); 
      FREP(5)
      {
         Vec   a      = playerCont[0].mouseDir - playerCont[0].ctrl.center();
         float rotAngle = Angle(a.zx());
         
         Vec dir = Vec(0, 0, 1);
         //dir.rotateY(-(playerCont[0].angle.x));
         dir.rotateY(rotAngle);
         dir.rotateY(DegToRad(Global::OFFSETS[i]));
         dir.normalize();
         dir += playerCont[0].ctrl.center();
         D.line(RED, playerCont[0].ctrl.center(), dir);
         //Ball(0.2, dir).draw();
      }
   }
   
   void DrawBeamSpells()
   {
      if(!playerCont.elms()) return;
      
      Color col[12] {RED, YELLOW, CYAN, ORANGE, GREEN, GREY, PURPLE, AZURE, WHITE, BROWN, BLACK, PINK};
      
      REPA(playerCont[0].beamSpellCont)
      {
         //D.line(RED, playerCont[0].beamSpellCont[i].spawnPos, playerCont[0].beamSpellCont[i].targetPos);         
         for(int j = 0; j < playerCont[0].beamSpellCont[i].beamCont.elms(); j++)
         {
            playerCont[0].beamSpellCont[i].beamCont[j].beamCapsule.draw(col[j]);
         }
      }
      REPA(playerCont[0].shieldBeamFanCont)
      {
         //D.line(RED, playerCont[0].beamSpellCont[i].spawnPos, playerCont[0].beamSpellCont[i].targetPos);         
         for(int j = 0; j < playerCont[0].shieldBeamFanCont[i].beamCont.elms(); j++)
         {
            playerCont[0].shieldBeamFanCont[i].beamCont[j].beamCapsule.draw(col[j]);
         }
      }
      
   }
   
   void DrawPosInFront()
   {
      if(!playerCont.elms()) return;
      
      Ball(0.2f, playerCont[0].posInFront).draw(CYAN, true);
   }
   
   void DrawSpellFinalShape()
   {
      if(!playerCont.elms()) return;
      
      switch(playerCont[0].spellElems.finalShape)
      {
         case ShieldShape:
         D.text(Vec2(0, -0.3f),  S+"shield");
         break;
         
         case BeamShape:
         D.text(Vec2(0, -0.3f),  S+"beam");
         break;
         
         case FanShape:
         D.text(Vec2(0, -0.3f),  S+"fan");
         break;
         
         case BasicShape:
         D.text(Vec2(0, -0.3f),  S+"basic");
         break;
         
         case ShieldBeamShape:
         D.text(Vec2(0, -0.3f),  S+"shield beam");
         break;
         
         case ShieldFanShape:
         D.text(Vec2(0, -0.3f),  S+"shield fan");
         break;
         
         case BeamFanShape:
         D.text(Vec2(0, -0.3f),  S+"beam fan");
         break;
         
         case ShieldBeamFanShape:
         D.text(Vec2(0, -0.3f),  S+"shield beam fan");
         break;
         
         default:
         D.text(Vec2(0, -0.3f),  S+"no shape");
         break;
      }
   }
   
   void DrawCastingState()
   {
      if(!playerCont.elms()) return;
      
      switch(playerCont[0].castingState)
      {
         case NoSpell:
         D.text(Vec2(-0.6f, 0), S+"nospell");
         break;
         
         case HasEmptySpell:
         D.text(Vec2(-0.6f, 0), S+"has empty");
         break;
         
         case IsCasting:
         D.text(Vec2(-0.6f, 0), S+"casting");
         break;
      }
   }
   
   void DrawWizardCastingDir()
   {
      if(!playerCont.elms()) return;
      
      Edge e(playerCont[0].ctrl.center(), playerCont[0].mouseDir);
      
   }
   
   void DrawWizardElems()
   {
      if(!playerCont.elms()) return;
      
      D.text(Vec2(0, 0.3f), S+playerCont[0].spellEntryCounter);
      D.text(Vec2(0, 0.8f), S+"water-"+playerCont[0].spellElems.water+" fire-"+playerCont[0].spellElems.fire+
                        " ground-"+playerCont[0].spellElems.ground+" energy-"+playerCont[0].spellElems.energy);
      D.text(Vec2(0, 0.9f), S+"shield-"+playerCont[0].spellElems.shieldShape+" beam-"+playerCont[0].spellElems.beamShape+
                        " fan-"+playerCont[0].spellElems.fanShape);
   }
   
   
/******************************************************************************/
   // ENEMIES
/******************************************************************************/
   
   void DrawTargetCount()
   {
      D.text(-0.8f, -0.8f, S+"targets "+EnemyManager::targets.elms());
      D.text(-0.8f, -0.9f, S+"valid "+EnemyManager::validTargets);
   }
   
   void DrawEnemySpawnerInfo()
   {
      REPA(enemySpawnerCont)
      {
         D.text(PosToScreen(enemySpawnerCont[i].pos()+Vec(0, 1, 0)), S+"ID "+enemySpawnerCont[i].spawnerID);
         
         if(enemySpawnerCont[i].enemyPtr != null)
         {
            D.text(PosToScreen(enemySpawnerCont[i].pos()+Vec(0, 0.5f, 0)), S+"Enemy loaded");
         }
         else
         {
            D.text(PosToScreen(enemySpawnerCont[i].pos()+Vec(0, 0.5f, 0)), S+"Enemy NOT loaded");
         }
      }
   }
   
   void DrawEnemyInfo()
   {
      if(enemiesCont.elms())
      {
         REPA(enemiesCont) D.text(PosToScreen(enemiesCont[i]->pos()+Vec(0, -0.5f, 0)), S+enemiesCont[i]->health);
         REPA(enemiesCont) D.text(PosToScreen(enemiesCont[i]->pos()+Vec(0, -2.5f, 0)), S+enemiesCont[i]->attackCooldown);
         REPA(enemiesCont) D.text(PosToScreen(enemiesCont[i]->pos()+Vec(0, -3, 0)), S+enemiesCont[i]->attackWindup);
         REPA(enemiesCont) D.text(PosToScreen(enemiesCont[i]->pos()+Vec(0, -4, 0)), S+enemiesCont[i]->wanderTimer);
         REPA(enemiesCont)
         {
            Ball(0.2f, enemiesCont[i]->posInfront).draw();
         }
         
         //REPA(enemiesCont) D.text(PosToScreen(enemiesCont[i].pos()+Vec(0, -1, 0)), S+enemiesCont[i].roll);
         REPA(enemiesCont)
         {
            Str state;
            if(enemiesCont[i]->state == IdleStateEnemy) state = "idle";
            if(enemiesCont[i]->state == FollowingStateEnemy) state = "follow";
            if(enemiesCont[i]->state == AttackingStateEnemy) state = "attack";
            if(enemiesCont[i]->state == DeadStateEnemy) state = "dead";
            D.text(PosToScreen(enemiesCont[i]->pos()+Vec(0, -0.9f, 0)), S+state);
         }
         REPA(enemiesCont) D.text(PosToScreen(enemiesCont[i]->pos()+Vec(0, -2, 0)), 
                                    (enemiesCont[i]->targetLocked) ? S+"has target" : S+"has no target");
         
         REPA(enemiesCont)
         {
            Vec pos = (enemiesCont[i]->targetPtr) ? enemiesCont[i]->targetPtr->pos() : enemiesCont[i]->ctrl.center();
            D.text(PosToScreen(pos), S+"target");
         }
         //REPA(enemiesCont) D.text(PosToScreen(enemiesCont[i].pos()+Vec(0, -1.2, 0)), S+enemiesCont[i].enemyID);
      }
      
   }
   
   void DrawEnemyRanges()
   {
      REPA(enemiesCont)
      {
         Ball(enemiesCont[i]->attackRange, enemiesCont[i]->ctrl.center()).draw(RED, false, 16);
         Ball(enemiesCont[i]->aggroRange , enemiesCont[i]->ctrl.center()).draw(YELLOW, false, 16);
      }
   }
   
/******************************************************************************/
   // FOLLOWERS
/******************************************************************************/
   
   void DrawFollowerInfo()
   {
      if(!followerCont.elms()) return;
      
      REPA(followerCont) D.text(PosToScreen(followerCont[i]->pos()+Vec(0, -1.5f, 0)), S+"state: "+followerCont[i]->state);
      //REPA(followerCont) D.text(PosToScreen(followerCont[i].pos()+Vec(0, -0.5, 0)), S+followerCont[i].health);
      REPA(followerCont) D.text(PosToScreen(followerCont[i]->pos()+Vec(0, -0.5f, 0)), S+followerCont[i]->charSpeed);
      REPA(followerCont) D.text(PosToScreen(followerCont[i]->pos()+Vec(0, -1, 0)), S+"locked "+followerCont[i]->targetLocked); ;
   }
   
   void DrawFollowerTarget()
   {
      REPA(followerCont)
      {
         if(followerCont[i]->targetPtr)
         {
            D.text(PosToScreen(followerCont[i]->targetPtr->pos()), S+"target");
         }
         else
         {
            if(playerCont.elms()) D.text(PosToScreen(playerCont[0].pos()), S+"target");
         }
      }
   }
   
   void DrawFollowerPosInFront()
   {
      if(!followerCont.elms()) return;
      
      REPA(followerCont)
      {
         Ball(0.2f, followerCont[i]->posInFront).draw(PINK, true);
      }
   }
   
   
   
   
}
/******************************************************************************/
