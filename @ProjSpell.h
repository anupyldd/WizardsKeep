/******************************************************************************/
class ProjSpell : public BaseSpell
{
public:
   
    ProjSpell();
    ProjSpell(int inProjNum, float inSpeed); // not implemented, use Set()
   ~ProjSpell();
   
   void Set(int inProjNum, float inSpeed);
   
   void AddToCont() override;
   
   void Update() override;
   
public:
   
   int   projNum;
   float offsetStep ;
   
   Memc<PlayerProj> projCont;
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
