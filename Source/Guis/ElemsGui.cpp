/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

// gui showing currently selected elements

ElemGui elemGui;
/******************************************************************************/
   void ElemGui::Init()
   {
      if(elemGuis.load(UID(3838760506, 1106279666, 818658998, 579298282)))
      {
         elem1Icon = &elemGuis.getImage("Elem1Icon");
         elem2Icon = &elemGuis.getImage("Elem2Icon");
         elem3Icon = &elemGuis.getImage("Elem3Icon");
         elem4Icon = &elemGuis.getImage("Elem4Icon");
         elem5Icon = &elemGuis.getImage("Elem5Icon");
         
         Gui += elemGuis;
         elemGuis.hide();
      }
      
      empty    = UID(3451501012, 1153892163, 4121791635, 2756454667);
      water    = UID(919009916, 1119688136, 1926146986, 3106599176);
      fire     = UID(2053155135, 1327206787, 3445421192, 2246318377);
      ground   = UID(323715736, 1272058481, 3834422419, 767861465);
      energy   = UID(3837869615, 1233213052, 1702340536, 1096901395);
      beam     = UID(3399588882, 1276648365, 901563791, 5459866);
      shield   = UID(1435645669, 1254605047, 2995150749, 1867363638);
      spread   = UID(888603330, 1135223459, 283640738, 198321460);      
   }
   void ElemGui::Clear()
   {
      elem1Icon->image = empty;
      elem2Icon->image = empty;
      elem3Icon->image = empty;
      elem4Icon->image = empty;
      elem5Icon->image = empty;
   }
   void ElemGui::Update()
   {
      if(!open) return;
      
      if(playerCont.elms())
      {
         Clear();
         entryCount = playerCont[0].spellEntryCounter;
         
         switch(playerCont[0].entryCont.elms())
         {
            case 0:
            break;
            
            case 1:
               {
                  elem1Icon->image = ImgFromEntry(playerCont[0].entryCont[0]);
               }
            break;
            
            case 2:
               {
                  elem1Icon->image = ImgFromEntry(playerCont[0].entryCont[0]);
                  elem2Icon->image = ImgFromEntry(playerCont[0].entryCont[1]);
               }
            break;
            
            case 3:
               {
                  elem1Icon->image = ImgFromEntry(playerCont[0].entryCont[0]);
                  elem2Icon->image = ImgFromEntry(playerCont[0].entryCont[1]);
                  elem3Icon->image = ImgFromEntry(playerCont[0].entryCont[2]);
               }
            break;
            
            case 4:
               {
                  elem1Icon->image = ImgFromEntry(playerCont[0].entryCont[0]);
                  elem2Icon->image = ImgFromEntry(playerCont[0].entryCont[1]);
                  elem3Icon->image = ImgFromEntry(playerCont[0].entryCont[2]);
                  elem4Icon->image = ImgFromEntry(playerCont[0].entryCont[3]);
               }
            break;
            
            case 5:
               {
                  elem1Icon->image = ImgFromEntry(playerCont[0].entryCont[0]);
                  elem2Icon->image = ImgFromEntry(playerCont[0].entryCont[1]);
                  elem3Icon->image = ImgFromEntry(playerCont[0].entryCont[2]);
                  elem4Icon->image = ImgFromEntry(playerCont[0].entryCont[3]);
                  elem5Icon->image = ImgFromEntry(playerCont[0].entryCont[4]);
               }
            break;
            
            default:
            break;
         }
      }
   }
   void ElemGui::Open()
   {
      elemGuis.show();
      open = true;
   }
   void ElemGui::Close()
   {
      elemGuis.hide();
      open = false;
   }
   ImagePtr ElemGui::ImgFromEntry(SPELL_ENTRY entry)
   {
      switch(entry)
      {
         case WATER_ENTRY:
            return water;        
         break;
         
         case FIRE_ENTRY:
            return fire;        
         break;
         
         case GROUND_ENTRY:
            return ground;        
         break;
         
         case ENERGY_ENTRY:
            return energy;        
         break;
         
         case BEAM_ENTRY:
            return beam;        
         break;
         
         case SHIELD_ENTRY:
            return shield;        
         break;
         
         case SPREAD_ENTRY:
            return spread;        
         break;
      }
      return empty;
   }
ElemGui::ElemGui() : empty( null), water( null), fire( null), ground( null), energy( null), beam( null), shield( null), spread( null) {}

/******************************************************************************/
