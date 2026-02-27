#pragma once
#include <iostream>
#include <vector>

using namespace std;
class clsString
{

private:
	string _Value;
	char _Letter;

public:

	clsString( )
	{
		_Value = " ";
	}
	clsString(string S1)
	{
		_Value = S1;
	}

	void setValue(string Value)
	{
		_Value = Value;
	}
	string getValue()
	{
		return _Value;
	}

	__declspec(property(get = getValue, put = setValue))string Value;


	static vector <string> Split(string S1, string Seperator)
	{
		vector <string> vSplit;

		string S = "";
		short pos = 0;

		while ((pos = S1.find(Seperator)) != std::string::npos)
		{

			S = S1.substr(0, pos);

			
			vSplit.push_back(S);

			S1.erase(0, pos + Seperator.length());
		}

		if (S1 != " ")
			vSplit.push_back(S1);

		return vSplit;

	}
	vector<string> Split()
	{
		return Split(_Value, " ");
	}

	static string FirstLetterFromEachWord(string S1)
	{
		bool isFirstLetter = true;
		string S = "";
		for (short i = 0; i < S1.length(); i++)
		{

			if (S1[i] != ' ' && isFirstLetter)
				S+= S1.at(i)+" ";

			isFirstLetter = (S1[i] == ' ' ? true : false);

		}
		return S;
	}
	string FirstLetterFromEachWord()
	{
		return FirstLetterFromEachWord(_Value);
	}

	static string UpperFirstLetterFromEachWord(string S1)
	{
		bool isFirstLetter = true;

		for (short i = 0; i < S1.length(); i++)
		{

			if (S1[i] != ' ' && isFirstLetter)
				S1[i] = toupper(S1[i]);

			isFirstLetter = (S1[i] == ' ' ? true : false);

		}
		return S1;
	}
	void UpperFirstLetterFromEachWord()
	{
		_Value= UpperFirstLetterFromEachWord(_Value);
	}

	static string LowerFirstLetterFromEachWord(string S1)
	{
		bool isFirstLetter = true;

		for (short i = 0; i < S1.length(); i++)
		{

			if (S1[i] != ' ' && isFirstLetter)
				S1[i] = tolower(S1[i]);

			isFirstLetter = (S1[i] == ' ' ? true : false);

		}
		return S1;
	}
	void LowerFirstLetterFromEachWord()
	{
		_Value= LowerFirstLetterFromEachWord(_Value);
	}

	static string UpperAllString(string S1)
	{
		for (short i = 0; i < S1.length(); i++)
		{
			S1[i] = toupper(S1[i]);
		}
		return S1;
	}
	void UpperAllString()
	{
		_Value= UpperAllString(_Value);
	}

	static string LowerAllString(string S1)
	{
		for (short i = 0; i < S1.length(); i++)
		{
			S1[i] = tolower(S1[i]);
		}
		return S1;
	}
	void LowerAllString()
	{
		_Value= LowerAllString(_Value);
	}

	static string InvertAllLetterCase(string S1)
	{
		for(short i=0;i<S1.length();i++)
		{
			S1[i] = (isupper(S1[i])) ? tolower(S1[i]):toupper(S1[i]);
		}
		return S1;
	}
	void InvertAllLetterCase()
	{
		_Value= InvertAllLetterCase(_Value);
	}

	static char InvertLetterCase(char Ch1)
	{
		return (isupper(Ch1) ? tolower(Ch1) : toupper(Ch1));
	}

	static short CountCapitalLetters(string S1)
	{
		short Counter = 0;
		for (short i = 0; i < S1.length(); i++)
		{
			if(isupper(S1[i]))
				Counter++;
		}
		return Counter;
	}
	short CountCapitalLetters()
	{
		return CountCapitalLetters(_Value);
	}

	static short CountSmallLetters(string S1)
	{
		short Counter = 0;
		for (short i = 0; i < S1.length(); i++)
		{
			if (islower(S1[i]))
				Counter++;
		}
		return Counter;
	}
	short CountSmallLetters()
	{
		return CountSmallLetters(_Value);
	}

	enum enWhatToCount{eSmall=0,eCapital=1,eAll=3};
	static short CountLetters(string S1, enWhatToCount What= enWhatToCount::eAll)
	{
			if (enWhatToCount::eSmall)
			{
				return CountSmallLetters(S1);
			}
			if(enWhatToCount::eCapital)
			{
				return CountCapitalLetters(S1);
			}
		short Counter = 0;
		for (short i = 0; i < S1.length(); i++)
		{

			if (S1[i] != ' ')
				Counter++;
		}
		return Counter;
	}
	
	static short CountSpecificLetters(string S1,char Ch1 ,bool MachAllCase=false)
	{

		short Counter = 0;
		for (short i = 0; i < S1.length(); i++)
		{
			if (MachAllCase)
			{
				if(tolower(S1[i]) == tolower(Ch1))
					Counter++;
			}
			else 
				if(S1[i] == Ch1)
				   Counter++;
		}
		return Counter;
	}
	short CountSpecificLetters(char Ch1, bool MachCase = false)
	{
		return CountSpecificLetters( Ch1,  MachCase);
	}

	static bool IsVowel(char Ch1)
	{
		char Ch = tolower(Ch1);
		return (Ch == 'a' || Ch == 'e' || Ch == 'i' || Ch == 'o' || Ch == 'u') ?
			true:false;
	}
	bool IsVowel()
	{
		return IsVowel(_Letter);
	}

	static short CountVowelLetters(string S1)
	{
		short Counter = 0;
		for (short i = 0; i < S1.length(); i++)
		{
			if (IsVowel(S1[i]))
				Counter++;
		}
		return Counter;
	}
	short CountVowelLetters()
	{
		return CountVowelLetters(_Value);
	}

	static short CountWords(string S1)
	{
		short Counter = 0;
		short pos =0;
		string Delm = " ";
		string NewS1 = "";

		while ((pos = S1.find(Delm)) != ::string::npos)
		{
			
			NewS1 = S1.substr(0, pos);
			if (NewS1 != "")
			{
				Counter++;
			}

			S1.erase(0, pos + Delm.length());
			

		}
		if (S1 != " ")
			Counter++;

		return Counter;
	}
	short CountWords()
	{
		return CountWords(_Value);
	}

	static string JoinString(vector <string> vS1, string Separate = " ")
	{
		string NewS1 = "";
		for (string& S : vS1)
		{
			NewS1 += S + " ";
		}
		return NewS1;
	}

	static string JoinString( string S1[],short Length,string Separate = " ")
	{
		string NewS1 = "";
		for (short i=0; i< Length; i++)
		{
			NewS1 += S1[i] + " ";
		}
		return NewS1;
	}
	
	static short Length(string S1)
	{
		return S1.length();
	}
	short Length()
	{
		return _Value.length();
	}

	static string RemovePunct(string S1)
	{
		string S = "";
		for (short i = 0; i < S1.length(); i++)
		{
			if (!ispunct(S1[i]))
			{
				S += S1[i];
			}
		}
		return S;
	}
	string RemovePunct()
	{
		return RemovePunct(_Value);
	}

	static string ReversString(string S1)
	{
		string NewS = "";
		//vector<string> veSplit = Split(S1, " ");
		//for(string &S:veSplit)
		//{
		for (short i = S1.length()-1; i >= 0; i--)
		{
			NewS += S1[i];
		}
		//}
		return NewS;
	}
	string ReversString()
	{
		return ReversString(_Value);
	}

	static string ReversWord(string S1)
	{
		string S = "";
		vector<string> veSplit=Split(S1," ");
		vector<string>::iterator iter = veSplit.end();

		while (iter != veSplit.begin())
		{
			--iter;
			S += *iter + " ";
		}

		S = S.substr(0, S.length() - 1);
		return S;
	}
	string ReversWord()
	{
		return ReversWord(_Value);
	}

	static string ReplaceWord(string Text,string StringToReplace, string NewString)
	{
		
		string S = "";
		short pos = 0;

		while ((pos = Text.find(StringToReplace)) != std::string::npos)
		{

			Text=Text.erase(pos, StringToReplace.length());
			Text=Text.insert(pos, NewString);

		}

		return Text;

	}
	
	static string TirmLeft(string S1)
	{
		string S = "";
		if (S1[0] != ' ')
		{
			return S1;
		}
		for (short i = 0; i < S1.length(); i++)
		{
			if (S1[i] != ' ' )
			{
				S1=S1.substr(i, S1.length()-1);
				return S1;
			}

		}
		return S1;
	}
	string TirmLeft()
	{
		return TirmLeft(_Value);
	}

	static string TirmRigth(string S1)
	{
		string S = "";
		if (S1[S1.length()-1] != ' ')
		{
			return S1;
		}

		for (short i =S1.length()-1; i >=0; i--)
		{
			if (S1[i] != ' ')
			{
				S1=S1.substr(0, i+1);
				return S1;
			}

		}
		return S1;
	}
	string TirmRigth()
	{
		return TirmRigth(_Value);
	}

	static string Tirm(string S1)
	{
		S1 = TirmLeft(S1);
		S1 = TirmRigth(S1);
		return S1;
	}
	string Tirm()
	{
		return Tirm(_Value);
	}
};
