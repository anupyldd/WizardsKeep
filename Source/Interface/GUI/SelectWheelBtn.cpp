/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

void SelectWheelBtn::Create(UID& inImgUID, UID& inImgH_UID)
{
   img  = inImgUID; 
   imgH = inImgH_UID;
   
   SetPos(Vec2Zero);
}

void SelectWheelBtn::Update(void (*func)())
{
   focused = OverImg();
   
   if(focused)
   {
      if(Ms.bp(0)) func();
   }
}

bool SelectWheelBtn::OverImg()
{
   if(Cuts(Ms.pos(), rect))
   {
      Vec2 ms = D.screenToPixel(Ms.pos())-D.screenToPixel(rect.lu());
      img->lockRead();
      pc = img->color(ms.x, ms.y);
      img->unlock();
      
      
      if(pc.a != 0)
      {
         return true;
      }
      else
      {
         return false;
      }
   }
   else
   {
      pc = TRANSPARENT;
      return false;
   }
}

void SelectWheelBtn::Draw()
{
    
   
   if(focused)
   {
      imgH->draw(rect);
   }
   else
   {
      img->draw(rect); 
   }
}

void SelectWheelBtn::Switch()
{
   //active = !active;
}

void SelectWheelBtn::SetPos(const Vec2& inPos)
{
   rect.setC(inPos, D.pixelToScreenSize(img->size()));
}

Vec2 SelectWheelBtn::GetSize()
{
   return D.pixelToScreenSize(img->size());
}

/******************************************************************************/
SelectWheelBtn::SelectWheelBtn() : img( null), imgH( null), focused( false) {}

/******************************************************************************/
