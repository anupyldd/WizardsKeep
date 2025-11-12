/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

ProjSpell::ProjSpell() : offsetStep( 30)
{
   AddToCont();
}

ProjSpell::ProjSpell(int inProjNum, float inSpeed)
   :
   projNum(inProjNum), offsetStep( 30)
{
   Set(projNum, inSpeed);
}

ProjSpell::~ProjSpell()
{
   
}

void ProjSpell::Set(int inProjNum, float inSpeed)
{
   
   for(int i = 0; i < inProjNum; i++)
   {
      Vec sp = playerCont[0].posInFront;
      
      Vec   a      = playerCont[0].mouseDir - playerCont[0].ctrl.center();
      float rotAngle = Angle(a.zx());
      
      Vec dir = Vec(0, 0, 1);
      dir.rotateY(rotAngle);
      dir.rotateY(DegToRad(Global::OFFSETS[i]));
      dir.normalize();
      dir += playerCont[0].ctrl.center();
      projCont.New().Set(elems, Global::OFFSETS[i], sp, playerCont[0].ctrl.center(), dir, 0.2f, 0.8f, 1.4f, true,
                        UID(3975839621, 1225737403, 4255353745, 1589437087), PLAYER_AG);
                        
      LogConsole(true); Log(S+dir+'\n');
   }
                                                                  
   
   int contSize = projCont.elms();
   for(int i = 0; i < contSize; i++)
   {
      for(int j = 0; j < contSize; j++)
      {
         projCont[i].projActor.ignore(projCont[j].projActor);
      }
   }
   
   REPA(projCont)
   {
      projCont[i].SetSpeed(inSpeed*90);
      projCont[i].Launch();
   }
}

void ProjSpell::AddToCont()
{
   if(playerSpellCont.include(this))
   {
      LogConsole(true);
      Log(S+"Added spell to base cont"+'\n');
   }
}

void ProjSpell::Update()
{
   if(projCont.elms() == 0)
   {
      valid = false;
      
      LogConsole(true);
      Log("Proj spell no longer valid\n");
      return;
   }
   
   REPA(projCont)
   {
      
    
      if(projCont[i].isValid)
      {
         LogConsole(true);
         Log(S+"Updating proj spell\n");
         
         projCont[i].Update();
      } 
   }

}

/******************************************************************************/
