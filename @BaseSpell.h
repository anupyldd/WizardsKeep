/******************************************************************************/
/******************************************************************************/
class BaseSpell
{
public:
   
    BaseSpell();
   ~BaseSpell();
   
   void SetElems(const SpellElems& inElems);
   void SetOwner(Game::Chr* inOwner);
   
   virtual void AddToCont();
   
   virtual void Update();
   
public:
   
   SpellElems  elems;
   
   int         finalDamage;
   
   Vec         spawnPos;
   Vec         targetPos;
   
   bool        valid ;
   
   Reference<Game::Chr> owner;
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
