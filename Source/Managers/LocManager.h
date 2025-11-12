/******************************************************************************/
namespace Loc
{
   extern Memx<LineNode>  nodes;
   extern Memx<Name>      names;
   extern Memx<Term>      terms;
   extern Memx<DialogOpt> dialogOptions;
   extern Memx<InterfaceTextNode> interfaceText;
   extern Str             lang;
} // namespace Loc
/******************************************************************************/
namespace Loc
{
   void Init();
   void CurrentLang();
   void ReadLocFile();
   void ReadInterfaceLocFile();
   Memc<Str> SeparateTag(const Str& inTag);
   int CheckTag(const Str& inStr);
   void NameTagToCharName(Str& inTag);
   Str FindName(const Str& inTag);
   LineNode* FindNode(const Str& inTag);
   LineNode* FindNodeByOpt(const Str& inOpt);
   void FindOption(LineNode& inNode);
   DialogOpt* FindOptByOpt(const Str& inOpt);
   Term* FindTerm(const Str& inTag);
   InterfaceTextNode* FindInterfaceNode(const Str& inTag);
} // namespace Loc
/******************************************************************************/
