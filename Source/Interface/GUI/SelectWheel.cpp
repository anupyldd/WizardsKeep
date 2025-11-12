/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

   void AddBeamShape    () { playerCont[0].AddBeamShape();     }
   void AddShieldShape  () { playerCont[0].AddShieldShape();   }
   void AddSpreadShape  () { playerCont[0].AddSpreadShape();   }
   
   void AddFireElem     () { playerCont[0].AddFireElem();      }
   void AddWaterElem    () { playerCont[0].AddWaterElem();     }
   void AddGroundElem   () { playerCont[0].AddGroundElem();    }
   void AddLightningElem() { playerCont[0].AddLightningElem(); }

/******************************************************************************/

void SelectWheel::Init()
{
   beamBtn     .Create(UID(660326938, 1226341496, 3477861249, 1615872261), UID(138507517, 1204581561, 2608033981, 740495472));
   shieldBtn   .Create(UID(1736848479, 1170527911, 2892824717, 2478882496), UID(2347224742, 1120442310, 2429835917, 2293672425));
   spreadBtn   .Create(UID(251127247, 1145426449, 2436539582, 3282078716), UID(368752444, 1294427896, 3392566704, 2223423968));
   fireBtn     .Create(UID(2366164802, 1111425591, 4087281076, 2076099367), UID(447247642, 1211521079, 897584776, 3196188380));
   waterBtn    .Create(UID(3809831740, 1205294847, 835675068, 1773976666), UID(2134142071, 1208595964, 4120950203, 2590243994));
   groundBtn   .Create(UID(1627453897, 1245426665, 2828754573, 2796006787), UID(2289926679, 1112683200, 2486661801, 3988322797));
   lightningBtn.Create(UID(2886459039, 1314097881, 3877898393, 2848304294), UID(671363165, 1206274405, 1292271807, 3251452834));

   rad = beamBtn.GetSize().x / 2;
}

void SelectWheel::ToggleVisibility()
{
   visible = !visible;
   
   if(visible) UpdatePos();
}

void SelectWheel::UpdatePos()
{
   Vec2 ms = Ms.pos(); 
   
   if(ms.x < -D.w()+rad) ms.x = -D.w()+rad;
   if(ms.x >  D.w()-rad) ms.x =  D.w()-rad;
   if(ms.y < -D.h()+rad) ms.y = -D.h()+rad;
   if(ms.y >  D.h()-rad) ms.y =  D.h()-rad;
   
   beamBtn     .SetPos(ms);
   shieldBtn   .SetPos(ms);
   spreadBtn   .SetPos(ms);
   fireBtn     .SetPos(ms);
   waterBtn    .SetPos(ms);
   groundBtn   .SetPos(ms);
   lightningBtn.SetPos(ms);
}

void SelectWheel::Update()
{
   if(!visible) return;
   
   beamBtn     .Update(AddBeamShape);
   shieldBtn   .Update(AddShieldShape);
   spreadBtn   .Update(AddSpreadShape);
   fireBtn     .Update(AddFireElem);
   waterBtn    .Update(AddWaterElem);
   groundBtn   .Update(AddGroundElem);
   lightningBtn.Update(AddLightningElem);
}

void SelectWheel::Draw()
{
   if(!visible) return;
   
   beamBtn     .Draw();
   shieldBtn   .Draw();
   spreadBtn   .Draw();
   fireBtn     .Draw();
   waterBtn    .Draw();
   groundBtn   .Draw();
   lightningBtn.Draw();
}

/******************************************************************************/
SelectWheel::SelectWheel() : visible( false) {}

/******************************************************************************/
