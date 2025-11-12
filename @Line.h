/******************************************************************************/
/******************************************************************************/
struct Line
{
   void Create(const Str& inName, const Str& inLine);
   void ExtractTerms();
   
   Str   name ; // name of char speaking
   StrEx line;
   int termCount ;
   Memc<Str> termsToinsert;
   Memc<int> termIndeces; // where to insert terms
   Memc<int> termEndIndeces; // where terms end

public:
   Line();
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
