/******************************************************************************/
struct LineNode   // dialogue branch
{
   void Create(const Str& inTag);
   void AddLine(const Str& inName, const Str& inLine);
   Str tag ;
   Str optTag ; // used when searching for tag from option
   Mems<Line>      lines;
   Mems<DialogOpt> options;

public:
   LineNode();
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
