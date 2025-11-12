/******************************************************************************/
extern Memc<BaseSpell*> playerSpellCont;
/******************************************************************************/
int CalculateFinalDamage(const SpellElems& inResist, const SpellElems& inDamage);
Color SpellColor(const SpellElems& inElems);
ImagePtr PaletteFromColor(const Color& inCol);
/******************************************************************************/
