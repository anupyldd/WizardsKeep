/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

/******************************************************************************/

/******************************************************************************/

BeamSpell::BeamSpell() : offset( 0), offsetStep( 10)
{
   
}

BeamSpell::BeamSpell(int inBeamNum, float inDuration, float inOffsetStep)
   : 
   beamNum(inBeamNum), 
   duration(inDuration),
   offsetStep(inOffsetStep), offset( 0)
{
   Set(inBeamNum, inDuration, inOffsetStep);
   
}

BeamSpell::~BeamSpell()
{
   
}

void BeamSpell::Set(int inBeamNum, float inDuration, float inOffsetStep)
{
   beamNum     = inBeamNum;
   duration    = inDuration;
   offsetStep  = inOffsetStep;
   
   for(int i = 0; i < beamNum; i++)
   {
      beamCont.New();
      beamCont.last().Set(true, true, false, playerCont[0].ctrl.center(), ScreenToPos(Ms.pos()), 0.2f, Global::OFFSETS[i], elems);
   }
}

void BeamSpell::Update()
{
   if(duration < 0 || !SpellManager::spellActive            || 
     (GeneralSettingsMenu::ctrlScheme == Click     && !Ms.b(1)) || 
     (GeneralSettingsMenu::ctrlScheme == TwinStick && !Ms.b(0)))
   {
      valid = false;
      SpellManager::spellActive = false;
      REPA(beamCont)
      {
         beamCont[i].Delete();
      }
      
      LogConsole(true);
      Log(S+"Beam spell deleted\n");
      
      return;
   }
   
   duration -= Time.d();
   
   REPA(beamCont)
   {
      beamCont[i].Update();
   }
}



/******************************************************************************/
   BeamCutsCallback::BeamCutsCallback(Beam& beam) : hitEnemy( false)
   {
      //owner = (beam.owner.valid() ? &beam.owner() : null);
   }
   bool BeamCutsCallback::hit(ActorInfo& actorInfo)
   {
      if(actorInfo.group == ENEMY_AG)
      {
         enemies.add((BaseCharacter*) actorInfo.obj);
         hitEnemy = true;
      }
      
      return true;
   }
   Beam::Beam() : beamRad( 2), isBSF( false) {LogConsole(true); Log(S+"Created Beam\n");}
   Beam::Beam(const Vec& inBeamStart, const Vec& inBeamEnd, float inOffset)
      : beamStart(inBeamStart), beamEnd(inBeamEnd), endOffset(inOffset), beamRad( 2), isBSF( false)
   {
      Capsule c(0.2f, inBeamStart, inBeamEnd);        
   }
   void Beam::Set(bool inBToPlayer, bool inMsDir, bool inIsBSF, const Vec& inBeamStart, const Vec& inBeamEnd, float inBeamRad, float inOffset, SpellElems& inElems)
   {
      belongsToPlayer = inBToPlayer;
      mouseDependant  = inMsDir;
      isBSF           = inIsBSF;
      if(isBSF) startPos = playerCont[0].ctrl.center();
      if(!mouseDependant) startMsDir = playerCont[0].mouseDir;
      beamCapsule.set(inBeamRad, inBeamStart, inBeamEnd);
      elems = inElems;
      endOffset = inOffset;
      beamRad = inBeamRad;

      /******************************************************************************/
      
      sparksStart.Create (UID(2027160373, 1180917753, 1708178840, 2427383429), VecI(4, 1, 4), RED, 100)
                 .SetMain(beamRad, 0.5f);
      sparksStart.main.palette(true);
      sparksStart.main.color = SpellColor(elems);
      sparksStart.main.palette_image = PaletteFromColor(sparksStart.main.color);
      sparksStart.main.glow = 200;
      sparksStart.main.glue = 1;
      sparksStart.main.damping = 0.9f;
      sparksStart.main.ang_vel = 5;
      sparksStart.main.vel_random = 2.7f;
      
      sparksEnd.Create (UID(2027160373, 1180917753, 1708178840, 2427383429), VecI(4, 1, 4), RED, 100)
                 .SetMain(beamRad, 0.5f);
      sparksEnd.main.palette(true);
      sparksEnd.main.color = SpellColor(elems);
      sparksEnd.main.palette_image = PaletteFromColor(sparksEnd.main.color);
      sparksEnd.main.glow = 200;
      sparksEnd.main.damping = 0.9f;
      sparksEnd.main.ang_vel = 5;
      sparksEnd.main.vel_random = 2.7f;
      
   }
   void Beam::Update()
   {
      
      Vec dir;
      
      if(belongsToPlayer)
      {
         if(isBSF) beamStart = startPos;
         else beamStart = playerCont[0].ctrl.center();
         
         if(mouseDependant) dir = playerCont[0].mouseDir-beamStart;
         else dir = startMsDir-beamStart;
         dir.rotateY(DegToRad(endOffset));
         dir *= Vec(100, 1, 100); 
      }  
      else
      {
         // TWEAK LATER IF NEEDED
         Vec dir = Vec(0, 0, 1);
         dir.rotateY(-lookAngle);
         dir.rotateY(DegToRad(endOffset));
         dir *= Vec(100, 1, 100);
         dir += beamStart;
      }
         
         
      PhysHit hit;
      if(Physics.ray(beamStart, dir, &hit, 
         ~IndexToFlag(PLAYER_AG) & ~IndexToFlag(HELPER_AG) & ~IndexToFlag(PROJ_AG) & 
         ~IndexToFlag(FOLLOWER_AG) & ~IndexToFlag(SHIELD_AG)))
      {
         beamEnd = hit.plane.pos;
      }
      else
      {
         beamEnd = dir;
      }
      
      beamCapsule.set(beamRad, beamStart, beamEnd);
      LogConsole(true);
      // collision check
      BeamCutsCallback bcc(T);
      Physics.cuts(beamCapsule, bcc, 
                   ~IndexToFlag(PLAYER_AG) & ~IndexToFlag(HELPER_AG) & ~IndexToFlag(PROJ_AG) & 
                   ~IndexToFlag(FOLLOWER_AG) & ~IndexToFlag(SHIELD_AG));
      
      if(bcc.hitEnemy)
      {
         REPA(bcc.enemies)
         {
            bcc.enemies[i]->UpdateHealth(-3);
         }
      }
      
   }
   void Beam::UpdateStartPos(const Vec& inPos)
   {
      beamStart = inPos; 
   }
   void Beam::UpdateLookAngle(float inAngle)
   {
      lookAngle = inAngle;
   }
   void Beam::UpdateOffset(float inChange)
   {
      endOffset += inChange;
   }
   void Beam::Draw()
   {
      switch(Renderer())
      {
         case RM_OPAQUE:
            Laser();
         break;
         
         case RM_PALETTE:
         //case RM_BLEND:
            sparksStart.Draw();
              sparksEnd.Draw();
         break;
      }
      
      
   }
   void Beam::Laser()
   {
      Mems<Vec> points;
      if(mouseDependant) points.add((belongsToPlayer) ? playerCont[0].posInFront : beamStart);
      else points.add(beamStart);
      if(isBSF)
      {
         Vec move = points[0];
         Vec mul = beamEnd-move;
         mul.normalize();
         mul *= distFromPlayer;
         points[0] += mul;
      }
      points.add(beamEnd);
      //if(isBSF) points[0] += Vec();
      Color main = SpellColor(elems);
      Color sec  = Color(main.r*Abs(Sin(Time.time())), main.g*Abs(Sin(Time.time()+0.5f)), main.b*Abs(Sin(Time.time()+1)), 255);
      main.a *= Abs(Sin(Time.time()));
      DrawLaser(main, sec, 1, beamRad, false, points);
      
      sparksStart.Update(points[0]);
        sparksEnd.Update(points[1]);
   }
   void Beam::Delete()
   {
      //beamActor.del();
      LogConsole(true); Log(S+"Deleted beam\n");
      sparksStart.Delete(); sparksEnd.Delete();
   }
BeamCutsCallback::BeamCutsCallback() : hitEnemy( false) {}

/******************************************************************************/
