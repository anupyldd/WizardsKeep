/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

void Interactable::create(Object& obj)
{
   super::create(obj);
   
   if(Param *par = obj.findParam("tag"))
   {
      tag = par->asText();
      //description = Loc::FindNode(tag);
   }
   else
   {
      LogConsole(true);
      Log(S+"Failed to load tag of interactable\n");
   }
   
   actor.group(OBJECT_AG);
}

bool Interactable::update()
{
   updateTimer -= Time.d();
   if(updateTimer < 0)
   {
      Hover();
      updateTimer = 0.05f;
   }
   if(hover && Ms.bp(0)) Describe();
   
   return true;
}

bool Interactable::Hover()
{
   PhysHit  physHit;
   Vec      mPos, mDir;
   ScreenToPosDir(Ms.pos(), mPos, mDir);
   
   if(Physics.ray(mPos, mDir*D.viewRange(), &physHit, 
                  ~IndexToFlag(PLAYER_AG) & ~IndexToFlag(FOLLOWER_AG) & ~IndexToFlag(ENEMY_AG))) 
   {
      if(physHit.group == OBJECT_AG)
      {
         hover = true;
      }
      else
      {
         hover = false;
      }
   }
   return hover;
}

void Interactable::Describe()
{
   dialogBox.Node(description);
   dialogBox.Show();
}

void Interactable::DrawOutline()
{
   if(!hover) return;
   
   switch(Renderer())
   {
      case RM_OUTLINE:
      {
         mesh->drawOutline(WHITE, matrixScaled());
         LogConsole(true);
      }
      break;
   }
}

/******************************************************************************/
Interactable::Interactable() : updateTimer( 0.05f) {}

/******************************************************************************/
