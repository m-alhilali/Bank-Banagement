#pragma once
#include <iostream>
#include "clsDate.h";

class clsUtil
{
private:

public:

	

	static void Srand()
	{
		srand((unsigned)time(NULL));
	}

	static int ReversNumber(int Number)
	{
		int Revers = 0;
		int Remainder = 0;
		while (Number > 0)
		{
			Remainder = Number % 10;
			Number = Number / 10;
			Revers = Revers * 10 + Remainder;

		}

		return Revers;
	}

	static void Swap(int& A, int& B)
	{
		int Temp;
		Temp = A;
		A = B;
		B = Temp;
	}
	static void Swap(double& A, double& B)
	{
		double Temp;
		Temp = A;
		A = B;
		B = Temp;
	}
	static void Swap(bool& A, bool& B)
	{
		bool Temp;
		Temp = A;
		A = B;
		B = Temp;
	}
	static void Swap(char& A, char& B)
	{
		char Temp;
		Temp = A;
		A = B;
		B = Temp;
	}
	static void Swap(string& A, string& B)
	{
		string Temp;
		Temp = A;
		A = B;
		B = Temp;
	}
	static void Swap(clsDate& D1, clsDate& D2)
	{
		clsDate Temp;
		Temp = D1;
		D1 = D2;
		D2 = Temp;
	}

	static int RandomNumber(int from, int to)
	{
		int Random = 0;
		Random = rand() % (to - from + 1) + from;
		return Random;
	}

	static void SuffleArray(int Array[],short Length)
	{
		for (int i = 0; i < Length; i++)
		{
			Swap(Array[RandomNumber(0, Length-1)], Array[RandomNumber(0, Length-1)]);
		}

	}
	static void SuffleArray(string Arr[], short Length)
	{
		for (int i = 0; i < Length; i++)
		{
			Swap(Arr[RandomNumber(0, Length-1)], Arr[RandomNumber(0, Length-1)]);
		}
	}
	static void SuffleVector(vector<string> &Words)
	{
		for (string &S:Words)
		{
			Swap(Words[RandomNumber(0, Words.size() - 1)], Words[RandomNumber(0, Words.size() - 1)]);
		}
	}

	static bool IsPalindromArray(const int& Number)
	{
		return (ReversNumber(Number) == Number);
	}
	static bool IsPalindromArray(int array[], const int& length)
	{
		for (int i = 0; i < length/2; i++)
		{
			if (array[i] != array[length - i - 1])
			{
				return false;
			}
		}
		return true;
	}
	static bool IsPalindromArray(const vector<string> &array)
	{
		short LengthVect = array.size();
		for (int i = 0; i < LengthVect /2; i++)
		{
			if (array[i] != array[LengthVect - i - 1])
			{
				return false;
			}
		}
		return true;
	}
	
	enum enCharType { CapitalLetter = 1, SmallLetter = 2, Digit = 3 ,MixChars=5,SpecialCharacter = 4};

	static char GetRandomCharacter(enCharType CharType)
	{
		if (CharType == enCharType::MixChars)
			CharType = enCharType(RandomNumber(1, 3));

		switch (CharType)
		{
		case enCharType::CapitalLetter:
			return char(RandomNumber(65, 90));
			break;
		case enCharType::SmallLetter:
			return char(RandomNumber(97, 122));
			break;
		case enCharType::SpecialCharacter:
			return char(RandomNumber(33, 47));
			break;
		case enCharType::Digit:
			return char(RandomNumber(48, 57));
			break;
		default:
			return char(RandomNumber(33, 122));
		}


	}
	static string GenerateWord(const enCharType &CharType, const short lenght)
	{

		string Word="";
		for (int i = 1; i <= lenght; i++)
		{
			Word = Word + GetRandomCharacter(CharType);

		}

		return Word;


	}
	static string GenerateKey(const enCharType& KeyType)
	{
		string Word;

		Word += GenerateWord(KeyType, 4) + "-";
		Word += GenerateWord(KeyType, 4) + "-";
		Word += GenerateWord(KeyType, 4) + "-";
		Word += GenerateWord(KeyType, 4);

		return Word;
	}
	static void GenerateKeys(enCharType KeyType,short Length)
	{
		for (int i = 0; i < Length; i++)
		{
			cout << "Key ["<<i+1<<"]  : " << GenerateKey(KeyType)<<"\n";
		}
		cout << endl;
		
	}
	static void FillArrayWithKeys(string Array[], const enCharType& KeyType, const int& Number)
	{
		for (int i = 0; i < Number; i++)
		{
			Array[i] = GenerateKey(KeyType);
		}
	}
	static vector<string> FillVectorWithKeys( const enCharType& KeyType, const int& Number)
	{
		vector <string>vKey;
		for (int i = 0; i < Number; i++)
		{
			vKey.push_back(GenerateKey(KeyType));
		}
		return vKey;
	}
	static void FillVectorWithKeys(vector<string>& vKey, const enCharType& KeyType, const int& Number)
	{
		vKey=FillVectorWithKeys(KeyType, Number);
	}

	static string Taps(short Length)
	{
		string Tap = "";
		for (short i = 0; i < Length; i++)
		{
			Tap += "\t";
		}
		return Tap;
	}

	static string EncryptText(string Text, short Key=2)
	{
		for (short l = 0; l < Text.length(); l++)
		{
			Text[l] = char((int)Text[l] + Key);
		}
		return Text;
	}
	static string DecryptText(string Text, short Key=2)
	{
		for (short l = 0; l < Text.length(); l++)
		{
			Text[l] = char((int)Text[l] - Key);
		}
		return Text;
	}

	static string NumberToString(long long N)
	{
		if (N == 0)
		{
			return "";
		}

		if (N > 0 && N <= 19)
		{
			string arr[] = { "", "One","Two","Three","Four","Five","Six","Seven","Eight","Nine", "Ten","Eleven","Twelfth","Thirteen","Fourteen","Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };
			return arr[N] + " ";
		}
		if (N > 19 && N <= 99)
		{
			string arr2[] = { "","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninty" };
			return (arr2[N / 10] + " " + NumberToString(N % 10));
		}
		if (N >= 100 && N <= 199)
		{
			return ("One Hundred " + NumberToString(N % 100));
		}
		if (N >= 200 && N <= 999)
		{
			return NumberToString(N / 100) + "Hundreds " + NumberToString(N % 100);
		}
		if (N >= 1000 && N <= 1999)
		{
			return ("One Thousand " + NumberToString(N % 1000));
		}
		if (N >= 2000 && N <= 999999)
		{
			return NumberToString(N / 1000) + "Thousands " + NumberToString(N % 1000);
		}
		if (N >= 1000000 && N <= 1999999)
		{
			return ("One Million " + NumberToString(N % 1000000));
		}
		if (N >= 20000000 && N <= 999999999)
		{
			return (NumberToString(N / 1000000) + "Millions " + NumberToString(N % 1000000));
		}
		if (N >= 1000000000 && N <= 1999999999)
		{
			return ("One Billion " + NumberToString(N % 1000000000));
		}
		if (N >= 10000000000 && N <= 999999999999)
		{
			return (NumberToString(N / 1000000000) + "Billions " + NumberToString(N % 1000000000));
		}
		else
		{
			return "";
		}

	}

};

