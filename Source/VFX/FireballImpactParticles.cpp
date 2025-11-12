/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

/******************************************************************************/

Memc<FireballimpactParticles> fireballimpactPartCont;

/******************************************************************************/

void SpawnFireballImpact(Vec& inPos, float inRad, float inLife)
{
   fireballimpactPartCont.New().Create(UID(746358497, 1201821984, 3613911950, 3788548591), VecI(6, 1, 6), PINK, 150);
   fireballimpactPartCont.last().SetMain(inRad, 1, true);
   fireballimpactPartCont.last().main.emitter_life = inLife;
   fireballimpactPartCont.last().main.fade_out = inLife;
   
   fireballimpactPartCont.last().main.palette(true).palette_image = UID(726838060, 1087954653, 3716951953, 3305490278);
   fireballimpactPartCont.last().main.color.a = 255;
   fireballimpactPartCont.last().main.radius_growth = 1.5f;
   fireballimpactPartCont.last().main.ang_vel = 1.2f;
   fireballimpactPartCont.last().main.vel_random = 5;
   fireballimpactPartCont.last().main.damping = 0.9f;
   fireballimpactPartCont.last().main.fade_in  = 0.1f;

   fireballimpactPartCont.last().life = inLife;
   fireballimpactPartCont.last().pos = inPos;
   
   LogConsole(true); Log(S+"Spawned fireball impact\n");
}

void SpawnGhostDeath(Vec& inPos, float inRad, float inLife)
{
   fireballimpactPartCont.New().Create(UID(746358497, 1201821984, 3613911950, 3788548591), VecI(6, 1, 6), PINK, 150);
   fireballimpactPartCont.last().SetMain(inRad, 1, true);
   fireballimpactPartCont.last().main.emitter_life = inLife;
   fireballimpactPartCont.last().main.fade_out = inLife;
   
   fireballimpactPartCont.last().main.palette(true).palette_image = UID(1171364296, 1283255230, 2308019131, 1390412593);
   fireballimpactPartCont.last().main.color.a = 255;
   fireballimpactPartCont.last().main.radius_growth = 1.5f;
   fireballimpactPartCont.last().main.ang_vel = 1.2f;
   fireballimpactPartCont.last().main.vel_random = 5;
   fireballimpactPartCont.last().main.damping = 0.9f;
   fireballimpactPartCont.last().main.fade_in  = 0.1f;

   fireballimpactPartCont.last().life = inLife;
   fireballimpactPartCont.last().pos = inPos;
   
   LogConsole(true); Log(S+"Spawned fireball impact\n");
}

void SpawnOrcDeath(Vec& inPos, float inRad, float inLife)
{
   fireballimpactPartCont.New().Create(UID(746358497, 1201821984, 3613911950, 3788548591), VecI(6, 1, 6), PINK, 150);
   fireballimpactPartCont.last().SetMain(inRad, 1, true);
   fireballimpactPartCont.last().main.emitter_life = inLife;
   fireballimpactPartCont.last().main.fade_out = inLife;
   
   fireballimpactPartCont.last().main.palette(true).palette_image = UID(3505989288, 1238366250, 2603857340, 2004823392);
   fireballimpactPartCont.last().main.color.a = 255;
   fireballimpactPartCont.last().main.radius_growth = 1.5f;
   fireballimpactPartCont.last().main.ang_vel = 1.2f;
   fireballimpactPartCont.last().main.vel_random = 5;
   fireballimpactPartCont.last().main.damping = 0.9f;
   fireballimpactPartCont.last().main.fade_in  = 0.1f;

   fireballimpactPartCont.last().life = inLife;
   fireballimpactPartCont.last().pos = inPos;
   
   LogConsole(true); Log(S+"Spawned fireball impact\n");
}

void SpawnDemonDeath(Vec& inPos, float inRad, float inLife)
{
   fireballimpactPartCont.New().Create(UID(746358497, 1201821984, 3613911950, 3788548591), VecI(6, 1, 6), PINK, 150);
   fireballimpactPartCont.last().SetMain(inRad, 1, true);
   fireballimpactPartCont.last().main.emitter_life = inLife;
   fireballimpactPartCont.last().main.fade_out = inLife;
   
   fireballimpactPartCont.last().main.palette(true).palette_image = UID(909886932, 1172201750, 98780821, 858953947);
   fireballimpactPartCont.last().main.color.a = 255;
   fireballimpactPartCont.last().main.radius_growth = 1.5f;
   fireballimpactPartCont.last().main.ang_vel = 1.2f;
   fireballimpactPartCont.last().main.vel_random = 5;
   fireballimpactPartCont.last().main.damping = 0.9f;
   fireballimpactPartCont.last().main.fade_in  = 0.1f;

   fireballimpactPartCont.last().life = inLife;
   fireballimpactPartCont.last().pos = inPos;
   
   LogConsole(true); Log(S+"Spawned fireball impact\n");
}

void SpawnSkeleDeath(Vec& inPos, float inRad, float inLife)
{
   fireballimpactPartCont.New().Create(UID(746358497, 1201821984, 3613911950, 3788548591), VecI(6, 1, 6), PINK, 150);
   fireballimpactPartCont.last().SetMain(inRad, 1, true);
   fireballimpactPartCont.last().main.emitter_life = inLife;
   fireballimpactPartCont.last().main.fade_out = inLife;
   
   fireballimpactPartCont.last().main.palette(true).palette_image = UID(1667088512, 1296560297, 2317089466, 2830862090);
   fireballimpactPartCont.last().main.color.a = 255;
   fireballimpactPartCont.last().main.radius_growth = 1.5f;
   fireballimpactPartCont.last().main.ang_vel = 1.2f;
   fireballimpactPartCont.last().main.vel_random = 5;
   fireballimpactPartCont.last().main.damping = 0.9f;
   fireballimpactPartCont.last().main.fade_in  = 0.1f;

   fireballimpactPartCont.last().life = inLife;
   fireballimpactPartCont.last().pos = inPos;
   
   LogConsole(true); Log(S+"Spawned fireball impact\n");
}
/******************************************************************************/
   void FireballimpactParticles::Init()
   {
      main.palette(true).palette_image = UID(726838060, 1087954653, 3716951953, 3305490278);
      main.color.a = 255;
      main.radius_growth = 1.5f;
      main.ang_vel = 1.2f;
      main.vel_random = 0.4f;
      main.fade_in  = 0;
   }
   void FireballimpactParticles::Update() 
{
      main.shape = pos;
      secondary.shape = pos;
      
      main.update();
      secondary.update();
      
      life -= Time.d();
      
      if(life < 0) Delete();
      
   }
   void FireballimpactParticles::Draw() 
{
      switch(Renderer())
      {
         case RM_PALETTE:
            main.draw();
         break;
         
         case RM_OPAQUE:
            //Ball(0.5, pos).draw(GREEN, true);
         break;
      }
      
   }
/******************************************************************************/
