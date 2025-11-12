/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/


/******************************************************************************/

BaseCharacter::BaseCharacter() : charSpeed( 1), speedMod( 1), moveState( None)
{
   
}

BaseCharacter::~BaseCharacter()
{
   
}
void BaseCharacter::UpdateHealth(int inChange)
{
   health += inChange;
}

void BaseCharacter::UpdateFacing(Vec inTarget)
{
   Vec2 rotateAngle(pos().z - inTarget.z, inTarget.x - pos().x);
   angle.x = LerpAngle(angle.x, Angle(-rotateAngle), 0.5f);
}

void BaseCharacter::MoveTo(const Vec& inTarget, float inOffset)
{
   UpdateFacing(inTarget);
   
   input.move.z = 1;
}

void BaseCharacter::Stop()
{
   input.move = VecI(0, 0, 0);
}

void BaseCharacter::SetCharSpeed(float inCharSpeed)
{
   charSpeed = inCharSpeed;
}

void BaseCharacter::CheckSpeedModMat()
{
   if(Game::World.hmMaterial(pos().xz())==UID(162508936, 1263090708, 3850614928, 3636325106)) speedMod = 0.5f;
   else speedMod = 1;
}

/******************************************************************************/
