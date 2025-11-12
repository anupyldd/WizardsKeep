/******************************************************************************/
/******************************************************************************/
struct DialogOpt // dialogue option
{
   void Create(const Str& inTag, const Str& inOption);
   void LinkNode();
   Str tag, optTag; // optTag is for searching nodes
   Str option;
   bool taken ;
   LineNode* node ; // node to which the option leads

public:
   DialogOpt();
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
