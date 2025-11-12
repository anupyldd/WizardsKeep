/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

Memc<BaseSpell*> playerSpellCont;

/******************************************************************************/

int CalculateFinalDamage(const SpellElems& inResist, const SpellElems& inDamage)
{
   return -10;
}

Color SpellColor(const SpellElems& inElems)
{
   int w = inElems.water,
       f = inElems.fire,
       g = inElems.ground,
       e = inElems.energy;
   
   if(w > f && w > g && w > e) return BLUE;
   if(f > w && f > g && f > e) return ORANGE;
   if(g > w && g > f && g > e) return BROWN;
   if(e > w && e > f && e > g) return YELLOW;
   if(w == g || w == e)        return CYAN;
   if(f == g || f == e)        return RED;

   return BLACK;
}

ImagePtr PaletteFromColor(const Color& inCol)
{
   ImagePtr pal = null;
   
   if(inCol == BLUE) pal   = UID(1171364296, 1283255230, 2308019131, 1390412593);
   if(inCol == ORANGE) pal = UID(2962464775, 1080885442, 3795758990, 2845446220);
   if(inCol == BROWN) pal  = UID(3505989288, 1238366250, 2603857340, 2004823392);
   if(inCol == YELLOW) pal = UID(1667088512, 1296560297, 2317089466, 2830862090);
   if(inCol == CYAN) pal   = UID(1430486018, 1088548170, 1254805129, 2138177939);
   if(inCol == RED) pal    = UID(909886932, 1172201750, 98780821, 858953947);
   
   return pal;
}

/******************************************************************************/

BaseSpell::BaseSpell() : valid( true)
{
   AddToCont();
}

BaseSpell::~BaseSpell()
{
   
}

void BaseSpell::SetElems(const SpellElems& inElems)
{
   elems = inElems;
}

void BaseSpell::SetOwner(Game::Chr* inOwner)
{
   this->owner = inOwner;
}

void BaseSpell::AddToCont()
{
   LogConsole(true);
   Log(S+"Hello from Base Spell's AddToCont()"+'\n');
}

void BaseSpell::Update()
{
   LogConsole(true);
   Log(S+"If you see this, virtual Update() does not work properly. rip."+'\n');
}
/******************************************************************************/
