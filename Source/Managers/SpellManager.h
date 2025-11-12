/******************************************************************************/
namespace SpellManager
{
   extern bool spellActive ;
   extern Memc<int> spellIDs;
} // namespace SpellManager
/******************************************************************************/
namespace SpellManager
{
   void RemoveWizardSpells();
   void RemoveEnemySpells();
   void RemoveFollowerSpells();
   void UpdateWizardSpells();
   void UpdateEnemySpells();
   void UpdateFollowerSpells();
} // namespace SpellManager
/******************************************************************************/
