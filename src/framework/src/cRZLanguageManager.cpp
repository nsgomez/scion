/*
 *  Scion - an open-source implementation of the Maxis GZCOM/RZCOM framework
 *  Copyright (C) 2026  Nelson Gomez (nsgomez) <nelson@ngomez.me>
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation, under
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, see <https://www.gnu.org/licenses/>.
 */

#include <clocale>
#include <mbctype.h>
#include <Windows.h>
#include "cRZLanguageManager.h"
#include "RZStringUtil.h"

extern void ConvertUTF8StringToDestinationFormat(cIGZString& str);

cRZLanguageManager::cRZLanguageManager() :
	cRZSystemService(RZSRVID_cRZLanguageManager, -3000000),
	mUnused(0),
	mLanguage(kGZLanguage_English),
	mCountry(kGZCountry_UnitedStates)
{
	mLanguageUtil.Init();
	mLanguageUtil.SetLanguage(kGZLanguage_English);
	mLanguageUtil.SetCountry(kGZCountry_UnitedStates);
}

cRZLanguageManager::~cRZLanguageManager()
{
	mLanguageUtil.Shutdown();
}

bool cRZLanguageManager::QueryInterface(GZIID iid, void** outPtr)
{
	switch (iid)
	{
	case GZIID_cIGZLanguageManager:
		*outPtr = static_cast<cIGZLanguageManager*>(this);
		break;

	case GZIID_cIGZSystemService:
		*outPtr = static_cast<cIGZSystemService*>(this);
		break;

	// FUTURE: missing a case for GZIID_cIGZUnknown
	default:
		return false;
	}

	static_cast<cIGZLanguageManager*>(this)->AddRef();
	return true;
}

bool cRZLanguageManager::Init()
{
	return true;
}

bool cRZLanguageManager::Shutdown()
{
	return true;
}

void cRZLanguageManager::AddAvailableLanguage(GZLanguage language)
{
	if (language <= kGZLanguage_MaxLimit)
	{
		mAvailableLanguages.insert(language);
	}
}

void cRZLanguageManager::RemoveAvailableLanguage(GZLanguage language)
{
	mAvailableLanguages.erase(language);
}

GZLanguage cRZLanguageManager::GetCurrentLanguage()
{
	return mLanguage;
}

bool cRZLanguageManager::SetCurrentLanguage(GZLanguage language)
{
	cRZString runtimeLibraryName;
	if (language == kGZLanguage_Current)
	{
		language = kGZLanguage_English;
	}

	if (language == mLanguage)
	{
		return true;
	}

	if (!CanSwitchToLanguage(language))
	{
		return false;
	}

	mLanguage = language;
	mLanguageUtil.SetLanguage(language);

	if (!GetLanguageRuntimeLibraryName(runtimeLibraryName, language))
	{
		return false;
	}

	if (setlocale(LC_ALL, runtimeLibraryName.c_str()) == 0)
	{
		return true;
	}

	_setmbcp(_MB_CP_LOCALE);
	return true;
}

bool cRZLanguageManager::CanSwitchToLanguage(GZLanguage language)
{
	if (mAvailableLanguages.empty())
	{
		return true;
	}
	else if (mAvailableLanguages.find(language) != mAvailableLanguages.end())
	{
		return true;
	}
	else
	{
		return false;
	}
}

uint32_t cRZLanguageManager::GetCurrentSystemLanguage()
{
	LCID lcid = GetUserDefaultLCID();
	return GetLanguageFromSystemLanguage((uint16_t)lcid);
}

uint32_t cRZLanguageManager::GetSystemLanguageFromLanguage(GZLanguage language)
{
	if (language == kGZLanguage_Current)
	{
		language = mLanguage;
	}

	switch (language)
	{
	case kGZLanguage_English:              return MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US);
	case kGZLanguage_English_UK:           return MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_UK);
	case kGZLanguage_French:               return MAKELANGID(LANG_FRENCH, SUBLANG_FRENCH);
	case kGZLanguage_German:               return MAKELANGID(LANG_GERMAN, SUBLANG_GERMAN);
	case kGZLanguage_Italian:              return MAKELANGID(LANG_ITALIAN, SUBLANG_ITALIAN);
	case kGZLanguage_Spanish:              return MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH);
	case kGZLanguage_Dutch:                return MAKELANGID(LANG_DUTCH, SUBLANG_DUTCH);
	case kGZLanguage_Danish:               return MAKELANGID(LANG_DANISH, SUBLANG_DEFAULT);
	case kGZLanguage_Swedish:              return MAKELANGID(LANG_SWEDISH, SUBLANG_SWEDISH);
	case kGZLanguage_Norwegian:            return MAKELANGID(LANG_NORWEGIAN, SUBLANG_DEFAULT);
	case kGZLanguage_Finnish:              return MAKELANGID(LANG_FINNISH, SUBLANG_DEFAULT);
	case kGZLanguage_Hebrew:               return MAKELANGID(LANG_HEBREW, SUBLANG_DEFAULT);
	case kGZLanguage_Russian:              return MAKELANGID(LANG_RUSSIAN, SUBLANG_DEFAULT);
	case kGZLanguage_Portuguese:           return MAKELANGID(LANG_PORTUGUESE, SUBLANG_PORTUGUESE);
	case kGZLanguage_Japanese:             return MAKELANGID(LANG_JAPANESE, SUBLANG_DEFAULT);
	case kGZLanguage_Polish:               return MAKELANGID(LANG_POLISH, SUBLANG_DEFAULT);
	case kGZLanguage_Chinese_Simplified:   return MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_SIMPLIFIED);
	case kGZLanguage_Chinese_Traditional:  return MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_TRADITIONAL);
	case kGZLanguage_Thai:                 return MAKELANGID(LANG_THAI, SUBLANG_DEFAULT);
	case kGZLanguage_Korean:               return MAKELANGID(LANG_KOREAN, SUBLANG_KOREAN);
	case kGZLanguage_Hindi:                return MAKELANGID(LANG_HINDI, SUBLANG_DEFAULT);
	case kGZLanguage_Arabic:               return MAKELANGID(LANG_ARABIC, SUBLANG_DEFAULT);
	case kGZLanguage_Bulgarian:            return MAKELANGID(LANG_BULGARIAN, SUBLANG_DEFAULT);
	case kGZLanguage_Ukrainian:            return MAKELANGID(LANG_UKRAINIAN, SUBLANG_DEFAULT);
	case kGZLanguage_Czech:                return MAKELANGID(LANG_CZECH, SUBLANG_DEFAULT);
	case kGZLanguage_Greek:                return MAKELANGID(LANG_GREEK, SUBLANG_DEFAULT);
	case kGZLanguage_Hungarian:            return MAKELANGID(LANG_HUNGARIAN, SUBLANG_DEFAULT);
	case kGZLanguage_Icelandic:            return MAKELANGID(LANG_ICELANDIC, SUBLANG_DEFAULT);
	case kGZLanguage_Romanian:             return MAKELANGID(LANG_ROMANIAN, SUBLANG_DEFAULT);
	case kGZLanguage_Slovak:               return MAKELANGID(LANG_SLOVAK, SUBLANG_DEFAULT);
	case kGZLanguage_Albanian:             return MAKELANGID(LANG_ALBANIAN, SUBLANG_DEFAULT);
	case kGZLanguage_Turkish:              return MAKELANGID(LANG_TURKISH, SUBLANG_DEFAULT);
	case kGZLanguage_Portuguese_Brazilian: return MAKELANGID(LANG_PORTUGUESE, SUBLANG_PORTUGUESE_BRAZILIAN);
	case kGZLanguage_Spanish_Mexican:      return MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_MEXICAN);
	case kGZLanguage_Vietnamese:           return MAKELANGID(LANG_VIETNAMESE, SUBLANG_DEFAULT);
	default:                               return 1;
	}
}

GZLanguage cRZLanguageManager::GetLanguageFromSystemLanguage(uint32_t systemLanguage)
{
	switch (systemLanguage & 0xFFFF)
	{
	case MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_UK):
	case MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_AUS):
	case MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_NZ):
	case MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_EIRE):
	case MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_SOUTH_AFRICA):
	case MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_JAMAICA):
	case MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_CARIBBEAN):
	case MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_BELIZE):
	case MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_TRINIDAD):
	case MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_ZIMBABWE):
	case MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_PHILIPPINES):
		return kGZLanguage_English_UK;

	case MAKELANGID(LANG_FRENCH, SUBLANG_FRENCH):
	case MAKELANGID(LANG_FRENCH, SUBLANG_FRENCH_BELGIAN):
	case MAKELANGID(LANG_FRENCH, SUBLANG_FRENCH_CANADIAN):
	case MAKELANGID(LANG_FRENCH, SUBLANG_FRENCH_SWISS):
	case MAKELANGID(LANG_FRENCH, SUBLANG_FRENCH_LUXEMBOURG):
	case MAKELANGID(LANG_FRENCH, SUBLANG_FRENCH_MONACO):
		return kGZLanguage_French;

	case MAKELANGID(LANG_GERMAN, SUBLANG_GERMAN):
	case MAKELANGID(LANG_GERMAN, SUBLANG_GERMAN_SWISS):
	case MAKELANGID(LANG_GERMAN, SUBLANG_GERMAN_AUSTRIAN):
	case MAKELANGID(LANG_GERMAN, SUBLANG_GERMAN_LUXEMBOURG):
	case MAKELANGID(LANG_GERMAN, SUBLANG_GERMAN_LIECHTENSTEIN):
		return kGZLanguage_German;

	case MAKELANGID(LANG_ITALIAN, SUBLANG_ITALIAN):
	case MAKELANGID(LANG_ITALIAN, SUBLANG_ITALIAN_SWISS):
		return kGZLanguage_Italian;

	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_MODERN):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_GUATEMALA):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_COSTA_RICA):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_PANAMA):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_DOMINICAN_REPUBLIC):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_VENEZUELA):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_COLOMBIA):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_PERU):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_ARGENTINA):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_ECUADOR):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_CHILE):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_URUGUAY):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_PARAGUAY):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_BOLIVIA):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_EL_SALVADOR):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_HONDURAS):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_NICARAGUA):
	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_PUERTO_RICO):
		return kGZLanguage_Spanish;

	case MAKELANGID(LANG_DUTCH, SUBLANG_DUTCH):
	case MAKELANGID(LANG_DUTCH, SUBLANG_DUTCH_BELGIAN):
		return kGZLanguage_Dutch;

	case MAKELANGID(LANG_DANISH, SUBLANG_DEFAULT):
		return kGZLanguage_Danish;

	case MAKELANGID(LANG_SWEDISH, SUBLANG_SWEDISH):
	case MAKELANGID(LANG_SWEDISH, SUBLANG_SWEDISH_FINLAND):
		return kGZLanguage_Swedish;

	case MAKELANGID(LANG_NORWEGIAN, SUBLANG_NORWEGIAN_BOKMAL):
	case MAKELANGID(LANG_NORWEGIAN, SUBLANG_NORWEGIAN_NYNORSK):
		return kGZLanguage_Norwegian;

	case MAKELANGID(LANG_FINNISH, SUBLANG_DEFAULT):
		return kGZLanguage_Finnish;

	case MAKELANGID(LANG_HEBREW, SUBLANG_DEFAULT):
		return kGZLanguage_Hebrew;

	case MAKELANGID(LANG_RUSSIAN, SUBLANG_DEFAULT):
		return kGZLanguage_Russian;

	case MAKELANGID(LANG_PORTUGUESE, SUBLANG_PORTUGUESE):
		return kGZLanguage_Portuguese;

	case MAKELANGID(LANG_JAPANESE, SUBLANG_DEFAULT):
		return kGZLanguage_Japanese;

	case MAKELANGID(LANG_POLISH, SUBLANG_DEFAULT):
		return kGZLanguage_Polish;

	case MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_SIMPLIFIED):
	case MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_SINGAPORE):
	case MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_MACAU):
		return kGZLanguage_Chinese_Simplified;

	case MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_TRADITIONAL):
	case MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_HONGKONG):
		return kGZLanguage_Chinese_Traditional;

	case MAKELANGID(LANG_THAI, SUBLANG_DEFAULT):
		return kGZLanguage_Thai;

	case MAKELANGID(LANG_KOREAN, SUBLANG_DEFAULT):
		return kGZLanguage_Korean;

	case MAKELANGID(LANG_HINDI, SUBLANG_DEFAULT):
		return kGZLanguage_Hindi;

	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_SAUDI_ARABIA):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_IRAQ):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_EGYPT):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_LIBYA):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_ALGERIA):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_MOROCCO):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_TUNISIA):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_OMAN):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_YEMEN):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_SYRIA):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_JORDAN):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_LEBANON):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_KUWAIT):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_UAE):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_BAHRAIN):
	case MAKELANGID(LANG_ARABIC, SUBLANG_ARABIC_QATAR):
		return kGZLanguage_Arabic;

	case MAKELANGID(LANG_BULGARIAN, SUBLANG_DEFAULT):
		return kGZLanguage_Bulgarian;

	case MAKELANGID(LANG_UKRAINIAN, SUBLANG_DEFAULT):
		return kGZLanguage_Ukrainian;

	case MAKELANGID(LANG_CZECH, SUBLANG_DEFAULT):
		return kGZLanguage_Czech;

	case MAKELANGID(LANG_GREEK, SUBLANG_DEFAULT):
		return kGZLanguage_Greek;

	case MAKELANGID(LANG_HUNGARIAN, SUBLANG_DEFAULT):
		return kGZLanguage_Hungarian;

	case MAKELANGID(LANG_ICELANDIC, SUBLANG_DEFAULT):
		return kGZLanguage_Icelandic;

	case MAKELANGID(LANG_ROMANIAN, SUBLANG_DEFAULT):
		return kGZLanguage_Romanian;

	case MAKELANGID(LANG_SLOVAK, SUBLANG_DEFAULT):
		return kGZLanguage_Slovak;

	case MAKELANGID(LANG_ALBANIAN, SUBLANG_DEFAULT):
		return kGZLanguage_Albanian;

	case MAKELANGID(LANG_TURKISH, SUBLANG_DEFAULT):
		return kGZLanguage_Turkish;

	case MAKELANGID(LANG_PORTUGUESE, SUBLANG_PORTUGUESE_BRAZILIAN):
		return kGZLanguage_Portuguese;

	case MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH_MEXICAN):
		return kGZLanguage_Spanish;

	case MAKELANGID(LANG_VIETNAMESE, SUBLANG_DEFAULT):
		return kGZLanguage_Vietnamese;

	default:
		return kGZLanguage_English;
	}
}

bool cRZLanguageManager::GetLanguageRuntimeLibraryName(cIGZString& name, GZLanguage language)
{
	if (language == kGZLanguage_Current)
	{
		language = mLanguage;
	}

	bool result = true;

	switch (language)
	{
	case kGZLanguage_English:              name.FromChar("english-us"); break;
	case kGZLanguage_English_UK:           name.FromChar("english-uk"); break;
	case kGZLanguage_French:               name.FromChar("french"); break;
	case kGZLanguage_German:               name.FromChar("german"); break;
	case kGZLanguage_Italian:              name.FromChar("italian"); break;
	case kGZLanguage_Spanish:              name.FromChar("spanish"); break;
	case kGZLanguage_Dutch:                name.FromChar("dutch"); break;
	case kGZLanguage_Danish:               name.FromChar("danish"); break;
	case kGZLanguage_Swedish:              name.FromChar("swedish"); break;
	case kGZLanguage_Norwegian:            name.FromChar("norwegian"); break;
	case kGZLanguage_Finnish:              name.FromChar("finnish"); break;
	case kGZLanguage_Hebrew:               name.FromChar("hebrew"); break;
	case kGZLanguage_Russian:
	case kGZLanguage_Bulgarian:
	case kGZLanguage_Cyrillic:
	case kGZLanguage_Ukrainian:            name.FromChar("russian"); break;
	case kGZLanguage_Portuguese:
	case kGZLanguage_Portuguese_Brazilian: name.FromChar("portuguese"); break;
	case kGZLanguage_Japanese:             name.FromChar("japanese"); break;
	case kGZLanguage_Polish:               name.FromChar("polish"); break;
	case kGZLanguage_Chinese_Simplified:   name.FromChar("chinese-simplified"); break;
	case kGZLanguage_Chinese_Traditional:  name.FromChar("chinese-traditional"); break;
	case kGZLanguage_Thai:                 name.FromChar("thai"); break;
	case kGZLanguage_Korean:               name.FromChar("korean"); break;
	case kGZLanguage_Hindi:                name.FromChar("hindi"); break;
	case kGZLanguage_Arabic:               name.FromChar("arabic"); break;
	case kGZLanguage_Czech:                name.FromChar("czech"); break;
	case kGZLanguage_Greek:                name.FromChar("greek"); break;
	case kGZLanguage_Hungarian:            name.FromChar("hungarian"); break;
	case kGZLanguage_Icelandic:            name.FromChar("icelandic"); break;
	case kGZLanguage_Romanian:             name.FromChar("romanian"); break;
	case kGZLanguage_Latin:                name.FromChar("latin"); break;
	case kGZLanguage_Slovak:               name.FromChar("slovak"); break;
	case kGZLanguage_Albanian:             name.FromChar("albanian"); break;
	case kGZLanguage_Turkish:              name.FromChar("turkish"); break;
	case kGZLanguage_French_Swiss:         name.FromChar("french-swiss"); break;
	case kGZLanguage_French_Canadian:      name.FromChar("french-canadian"); break;
	case kGZLanguage_French_Belgian:       name.FromChar("french-belgian"); break;
	case kGZLanguage_German_Swiss:         name.FromChar("german-swiss"); break;
	case kGZLanguage_Italian_Swiss:        name.FromChar("italian-swiss"); break;
	case kGZLanguage_Dutch_Belgian:        name.FromChar("dutch-belgian"); break;
	case kGZLanguage_Spanish_Mexican:      name.FromChar("spanish-mexican"); break;
	case kGZLanguage_Tagalog:              name.FromChar("tagalog"); break;
	case kGZLanguage_Vietnamese:           name.FromChar("vietnamese"); break;
	default:
		result = false;
		break;
	}

	return result;
}

bool cRZLanguageManager::GetNextAvailableLanguage(uint32_t& language)
{
	while (language <= kGZLanguage_MaxLimit)
	{
		++language;
		if (CanSwitchToLanguage((GZLanguage)language))
		{
			return true;
		}
	}

	++language;
	return false;
}

bool cRZLanguageManager::GetLanguageDirectoryName(cIGZString& name, GZLanguage language)
{
	if (language == kGZLanguage_Current)
	{
		language = mLanguage;
	}

	switch (language)
	{
	case kGZLanguage_English_UK:           name.FromChar("UKEnglsh"); break;
	case kGZLanguage_Chinese_Simplified:   name.FromChar("SChinese"); break;
	case kGZLanguage_Chinese_Traditional:  name.FromChar("TChinese"); break;
	case kGZLanguage_Norwegian:            name.FromChar("Norwgian"); break;
	case kGZLanguage_Portuguese:           name.FromChar("Portuges"); break;
	case kGZLanguage_Bulgarian:            name.FromChar("Blgarian"); break;
	case kGZLanguage_Hungarian:            name.FromChar("Hngarian"); break;
	case kGZLanguage_Icelandic:            name.FromChar("Icelandc"); break;
	case kGZLanguage_Portuguese_Brazilian: name.FromChar("Portgese"); break;
	case kGZLanguage_French_Swiss:         name.FromChar("SFrench");  break;
	case kGZLanguage_French_Canadian:      name.FromChar("CFrench");  break;
	case kGZLanguage_French_Belgian:       name.FromChar("BFrench");  break;
	case kGZLanguage_German_Swiss:         name.FromChar("SGerman");  break;
	case kGZLanguage_Italian_Swiss:        name.FromChar("SItalian"); break;
	case kGZLanguage_Dutch_Belgian:        name.FromChar("BDutch");   break;
	case kGZLanguage_Spanish_Mexican:      name.FromChar("MSpanish"); break;
	case kGZLanguage_Vietnamese:           name.FromChar("Vietnmse"); break;
	default:
		GetLanguageEnglishName(name, language);
		break;
	}

	return name.Strlen() != 0;
}

bool cRZLanguageManager::GetLanguageEnglishName(cIGZString& name, GZLanguage language)
{
	if (language == kGZLanguage_Current)
	{
		language = mLanguage;
	}

	switch (language)
	{
	case kGZLanguage_English:              name.FromChar("English"); break;
	case kGZLanguage_English_UK:           name.FromChar("UK English"); break;
	case kGZLanguage_French:               name.FromChar("French"); break;
	case kGZLanguage_German:               name.FromChar("German"); break;
	case kGZLanguage_Italian:              name.FromChar("Italian"); break;
	case kGZLanguage_Spanish:              name.FromChar("Spanish"); break;
	case kGZLanguage_Dutch:                name.FromChar("Dutch"); break;
	case kGZLanguage_Danish:               name.FromChar("Danish"); break;
	case kGZLanguage_Swedish:              name.FromChar("Swedish"); break;
	case kGZLanguage_Norwegian:            name.FromChar("Norwegian"); break;
	case kGZLanguage_Finnish:              name.FromChar("Finnish"); break;
	case kGZLanguage_Hebrew:               name.FromChar("Hebrew"); break;
	case kGZLanguage_Russian:              name.FromChar("Russian"); break;
	case kGZLanguage_Portuguese:           name.FromChar("Portuguese"); break;
	case kGZLanguage_Japanese:             name.FromChar("Japanese"); break;
	case kGZLanguage_Polish:               name.FromChar("Polish"); break;
	case kGZLanguage_Chinese_Simplified:   name.FromChar("Simplified Chinese"); break;
	case kGZLanguage_Chinese_Traditional:  name.FromChar("Traditional Chinese"); break;
	case kGZLanguage_Thai:                 name.FromChar("Thai"); break;
	case kGZLanguage_Korean:               name.FromChar("Korean"); break;
	case kGZLanguage_Hindi:                name.FromChar("Hindi"); break;
	case kGZLanguage_Arabic:               name.FromChar("Arabic"); break;
	case kGZLanguage_Bulgarian:            name.FromChar("Bulgarian"); break;
	case kGZLanguage_Cyrillic:             name.FromChar("Cyrillic"); break;
	case kGZLanguage_Ukrainian:            name.FromChar("Ukranian"); break;
	case kGZLanguage_Czech:                name.FromChar("Czech"); break;
	case kGZLanguage_Greek:                name.FromChar("Greek"); break;
	case kGZLanguage_Hungarian:            name.FromChar("Hungarian"); break;
	case kGZLanguage_Icelandic:            name.FromChar("Icelandic"); break;
	case kGZLanguage_Romanian:             name.FromChar("Romanian"); break;
	case kGZLanguage_Latin:                name.FromChar("Latin"); break;
	case kGZLanguage_Slovak:               name.FromChar("Slovak"); break;
	case kGZLanguage_Albanian:             name.FromChar("Albanian"); break;
	case kGZLanguage_Turkish:              name.FromChar("Turkish"); break;
	case kGZLanguage_Portuguese_Brazilian: name.FromChar("Brazilian Portuguese"); break;
	case kGZLanguage_French_Swiss:         name.FromChar("Swiss French"); break;
	case kGZLanguage_French_Canadian:      name.FromChar("Canadian French"); break;
	case kGZLanguage_French_Belgian:       name.FromChar("Belgian French"); break;
	case kGZLanguage_German_Swiss:         name.FromChar("Swiss German"); break;
	case kGZLanguage_Italian_Swiss:        name.FromChar("Swiss Italian"); break;
	case kGZLanguage_Dutch_Belgian:        name.FromChar("Belgian Dutch"); break;
	case kGZLanguage_Spanish_Mexican:      name.FromChar("Mexican Spanish"); break;
	case kGZLanguage_Tagalog:              name.FromChar("Tagalog"); break;
	case kGZLanguage_Vietnamese:           name.FromChar("Vietnamese"); break;
	default:
		name.FromChar("");
		return false;
	}

	return true;
}

bool cRZLanguageManager::GetLanguageLocalName(cIGZString& name, GZLanguage language)
{
	bool translated = true;
	char const* untranslated = "Untranslated";

	if (language == kGZLanguage_Current)
	{
		language = mLanguage;
	}

	switch (language)
	{
	case kGZLanguage_English:
	case kGZLanguage_English_UK:
		name.FromChar("English");
		break;

	case kGZLanguage_French:
		name.FromChar("Franc\xc3\x87""ais");
		break;

	case kGZLanguage_German:
		name.FromChar("Deutsch");
		break;

	case kGZLanguage_Italian:
		name.FromChar("Italiano");
		break;

	case kGZLanguage_Spanish:
		name.FromChar("Espa\xc3\xb1ol");
		break;

	case kGZLanguage_Dutch:
		name.FromChar("Nederlands");
		break;

	case kGZLanguage_Danish:
		name.FromChar("Dansk");
		break;

	case kGZLanguage_Swedish:
		name.FromChar("Svensk");
		break;

	case kGZLanguage_Norwegian:
	case kGZLanguage_Hebrew:
	case kGZLanguage_Russian:
	case kGZLanguage_Japanese:
	case kGZLanguage_Polish:
	case kGZLanguage_Chinese_Simplified:
	case kGZLanguage_Chinese_Traditional:
	case kGZLanguage_Thai:
	case kGZLanguage_Korean:
		name.FromChar(untranslated);
		break;

	case kGZLanguage_Finnish:
		name.FromChar("Suomi");
		break;

	case kGZLanguage_Portuguese:
	case kGZLanguage_Portuguese_Brazilian:
		name.FromChar("Portugues");
		break;

	default:
		break;
	}

	// FUTURE: base game really seems to invert this condition by accident
	if (name.Strlen() != 0)
	{
		name.FromChar(untranslated);
		translated = false;
	}

	ConvertUTF8StringToDestinationFormat(name);
	return translated;
}

bool cRZLanguageManager::GetLanguageIDFromLanguageEnglishName(cIGZString const& name, GZLanguage& language)
{
	cRZString tmp;
	for (uint32_t i = 1; i <= kGZLanguage_MaxLimit; i++)
	{
		if (!GetLanguageEnglishName(tmp, (GZLanguage)i))
		{
			continue;
		}

		if (mLanguageUtil.CompareStrings(name, tmp, false /* caseSensitive */) == 0)
		{
			language = (GZLanguage)i;
			return true;
		}
	}

	language = kGZLanguage_English;
	return false;
}

bool cRZLanguageManager::GetLanguageIDFromLanguageLocalName(cIGZString const& name, GZLanguage& language)
{
	cRZString tmp;
	for (uint32_t i = 1; i <= kGZLanguage_MaxLimit; i++)
	{
		if (!GetLanguageLocalName(tmp, (GZLanguage)i))
		{
			continue;
		}

		if (mLanguageUtil.CompareStrings(name, tmp, false /* caseSensitive */) == 0)
		{
			language = (GZLanguage)i;
			return true;
		}
	}

	language = kGZLanguage_English;
	return false;
}

bool cRZLanguageManager::GetLanguageIDFromEitherEnglishOrLocalName(cIGZString& name, GZLanguage& language)
{
	cRZString tmp(name);
	bool result = GetLanguageIDFromEitherEnglishOrLocalName(tmp, language); // FUTURE: infinite recursion? wtf

	if (result)
	{
		name.FromChar(tmp.Data());
	}

	return result;
}

bool cRZLanguageManager::GetLanguageEnglishNameFromLanguageID(cIGZString& name, GZLanguage language)
{
	return GetLanguageEnglishName(name, language);
}

bool cRZLanguageManager::GetLanguageLocalNameFromLanguageID(cIGZString& name, GZLanguage language)
{
	return GetLanguageLocalName(name, language);
}

uint32_t cRZLanguageManager::GetLanguageIDAlias(GZLanguage language)
{
	if (language == kGZLanguage_Current)
	{
		language = mLanguage;
	}

	if (language == kGZLanguage_English_UK)
	{
		return kGZLanguage_English;
	}

	if (language == kGZLanguage_French_Swiss
		|| language == kGZLanguage_French_Canadian
		|| language == kGZLanguage_French_Belgian)
	{
		return kGZLanguage_French;
	}

	if (language == kGZLanguage_German_Swiss)
	{
		return kGZLanguage_German;
	}

	if (language == kGZLanguage_Italian_Swiss)
	{
		return kGZLanguage_Italian;
	}

	if (language == kGZLanguage_Dutch_Belgian)
	{
		return kGZLanguage_Dutch;
	}

	if (language == kGZLanguage_Spanish_Mexican)
	{
		return kGZLanguage_Spanish;
	}

	if (language == kGZLanguage_Bulgarian
		|| language == kGZLanguage_Ukrainian
		|| language == kGZLanguage_Cyrillic)
	{
		return kGZLanguage_Russian;
	}

	return language;
}

bool cRZLanguageManager::GetISO639LanguageCodeFromLanguageID(cIGZString& code, GZLanguage language)
{
	if (language == kGZLanguage_Current)
	{
		language = mLanguage;
	}

	switch (language)
	{
	case kGZLanguage_English:              code.FromChar("en"); break;
	case kGZLanguage_English_UK:           code.FromChar("uk"); break; // FUTURE: this should just be "en", this is mis-set to Ukrainian
	case kGZLanguage_French:
	case kGZLanguage_French_Swiss:
	case kGZLanguage_French_Canadian:
	case kGZLanguage_French_Belgian:       code.FromChar("fr"); break;
	case kGZLanguage_German:               code.FromChar("de"); break;
	case kGZLanguage_Italian:
	case kGZLanguage_Italian_Swiss:        code.FromChar("it"); break;
	case kGZLanguage_Spanish:              code.FromChar("es"); break;
	case kGZLanguage_Dutch:
	case kGZLanguage_Dutch_Belgian:        code.FromChar("nl"); break;
	case kGZLanguage_Danish:               code.FromChar("da"); break;
	case kGZLanguage_Swedish:              code.FromChar("sv"); break;
	case kGZLanguage_Norwegian:            code.FromChar("no"); break;
	case kGZLanguage_Finnish:              code.FromChar("fi"); break;
	case kGZLanguage_Hebrew:               code.FromChar("iw"); break;
	case kGZLanguage_Russian:
	case kGZLanguage_Cyrillic:             code.FromChar("ru"); break;
	case kGZLanguage_Portuguese:
	case kGZLanguage_Portuguese_Brazilian: code.FromChar("pt"); break;
	case kGZLanguage_Japanese:             code.FromChar("ja"); break;
	case kGZLanguage_Polish:               code.FromChar("pl"); break;
	case kGZLanguage_Chinese_Simplified:
	case kGZLanguage_Chinese_Traditional:  code.FromChar("zh"); break;
	case kGZLanguage_Thai:                 code.FromChar("th"); break;
	case kGZLanguage_Korean:               code.FromChar("ko"); break;
	case kGZLanguage_Hindi:                code.FromChar("hi"); break;
	case kGZLanguage_Arabic:               code.FromChar("ar"); break;
	case kGZLanguage_Bulgarian:            code.FromChar("bg"); break;
	case kGZLanguage_Ukrainian:            code.FromChar("uk"); break;
	case kGZLanguage_Czech:                code.FromChar("cs"); break;
	case kGZLanguage_Greek:                code.FromChar("el"); break;
	case kGZLanguage_Hungarian:            code.FromChar("hu"); break;
	case kGZLanguage_Icelandic:            code.FromChar("is"); break;
	case kGZLanguage_Romanian:             code.FromChar("ro"); break;
	case kGZLanguage_Latin:                code.FromChar("la"); break;
	case kGZLanguage_Slovak:               code.FromChar("sk"); break;
	case kGZLanguage_Albanian:             code.FromChar("al"); break;
	case kGZLanguage_Turkish:              code.FromChar("tr"); break;
	case kGZLanguage_German_Swiss:         code.FromChar("gr"); break; // FUTURE: not a real ISO code
	case kGZLanguage_Spanish_Mexican:      code.FromChar("sp"); break; // FUTURE: not a real ISO code
	case kGZLanguage_Tagalog:              code.FromChar("tl"); break;
	case kGZLanguage_Vietnamese:           code.FromChar("vi"); break;
	default:                               code.FromChar(""); return false;
	}

	return true;

	return true;
}

bool cRZLanguageManager::GetISO639LanguageIDFromLanguageCode(cIGZString const& code, GZLanguage& language)
{
	cRZString tmp;
	for (uint32_t i = 1; i <= kGZLanguage_MaxLimit; i++)
	{
		if (!GetISO639LanguageCodeFromLanguageID(tmp, (GZLanguage)i))
		{
			continue;
		}

		if (mLanguageUtil.CompareStrings(code, tmp, false /* caseSensitive */) == 0)
		{
			language = (GZLanguage)i;
			return true;
		}
	}

	language = kGZLanguage_English;
	return false;
}

bool cRZLanguageManager::GetISO3166CountryCodeFromCountryID(cIGZString& code, GZCountry country)
{
	if (country == kGZCountry_Default)
	{
		country = mCountry;
	}

	switch (country)
	{
	case kGZCountry_Albania:       code.FromChar("al"); break;
	case kGZCountry_Argentina:     code.FromChar("ar"); break;
	case kGZCountry_Australia:     code.FromChar("au"); break;
	case kGZCountry_Austria:       code.FromChar("at"); break;
	case kGZCountry_Belgium:       code.FromChar("be"); break;
	case kGZCountry_Brazil:        code.FromChar("br"); break;
	case kGZCountry_Bulgaria:      code.FromChar("bg"); break;
	case kGZCountry_Canada:        code.FromChar("ca"); break;
	case kGZCountry_Chile:         code.FromChar("cl"); break;
	case kGZCountry_China:         code.FromChar("cn"); break;
	case kGZCountry_Colombia:      code.FromChar("co"); break;
	case kGZCountry_Cuba:          code.FromChar("cu"); break;
	case kGZCountry_CzechRepublic: code.FromChar("cz"); break;
	case kGZCountry_Denmark:       code.FromChar("dk"); break;
	case kGZCountry_Egypt:         code.FromChar("eg"); break;
	case kGZCountry_Finland:       code.FromChar("fi"); break;
	case kGZCountry_France:        code.FromChar("fr"); break;
	case kGZCountry_Georgia:       code.FromChar("ge"); break;
	case kGZCountry_Germany:       code.FromChar("de"); break;
	case kGZCountry_Greece:        code.FromChar("gr"); break;
	case kGZCountry_HongKong:      code.FromChar("hk"); break;
	case kGZCountry_Hungary:       code.FromChar("hu"); break; // FUTURE: actual typo in base game
	case kGZCountry_Iceland:       code.FromChar("is"); break;
	case kGZCountry_India:         code.FromChar("in"); break;
	case kGZCountry_Iran:          code.FromChar("ir"); break;
	case kGZCountry_Iraq:          code.FromChar("iq"); break;
	case kGZCountry_Ireland:       code.FromChar("ie"); break;
	case kGZCountry_Israel:        code.FromChar("il"); break;
	case kGZCountry_Italy:         code.FromChar("it"); break;
	case kGZCountry_Japan:         code.FromChar("jp"); break;
	case kGZCountry_Korea:         code.FromChar("kr"); break;
	case kGZCountry_Mexico:        code.FromChar("mx"); break;
	case kGZCountry_Netherlands:   code.FromChar("nl"); break;
	case kGZCountry_NewZealand:    code.FromChar("nz"); break;
	case kGZCountry_Norway:        code.FromChar("no"); break;
	case kGZCountry_Philippines:   code.FromChar("ph"); break;
	case kGZCountry_Poland:        code.FromChar("pl"); break;
	case kGZCountry_Portugal:      code.FromChar("pt"); break;
	case kGZCountry_Romania:       code.FromChar("ro"); break;
	case kGZCountry_Russia:        code.FromChar("ru"); break;
	case kGZCountry_Singapore:     code.FromChar("sg"); break;
	case kGZCountry_Slovakia:      code.FromChar("sk"); break;
	case kGZCountry_Slovenia:      code.FromChar("si"); break;
	case kGZCountry_Spain:         code.FromChar("es"); break;
	case kGZCountry_Sweden:        code.FromChar("se"); break;
	case kGZCountry_Switzerland:   code.FromChar("ch"); break;
	case kGZCountry_Syria:         code.FromChar("sy"); break;
	case kGZCountry_Taiwan:        code.FromChar("tw"); break;
	case kGZCountry_Thailand:      code.FromChar("th"); break;
	case kGZCountry_Turkey:        code.FromChar("tr"); break;
	case kGZCountry_Ukraine:       code.FromChar("ua"); break;
	case kGZCountry_UnitedKingdom: code.FromChar("gb"); break;
	case kGZCountry_UnitedStates:  code.FromChar("us"); break;
	case kGZCountry_Vietnam:       code.FromChar("vn"); break;
	case kGZCountry_Yugoslavia:    code.FromChar("yu"); break;
	default:                       code.FromChar(""); return false;
	}

	return true;
}

bool cRZLanguageManager::GetISO3166CountryIDFromCountryCode(cIGZString const& code, GZCountry& country)
{
	cRZString tmp;
	for (uint32_t i = 1; i <= kGZCountry_MaxLimit; i++)
	{
		if (!GetISO3166CountryCodeFromCountryID(tmp, (GZCountry)i))
		{
			continue;
		}

		if (mLanguageUtil.CompareStrings(code, tmp, false /* caseSensitive */) == 0)
		{
			country = (GZCountry)i;
			return true;
		}
	}

	country = kGZCountry_UnitedStates;
	return false;
}

GZCountry cRZLanguageManager::GetCurrentCountry()
{
	return mCountry;
}

bool cRZLanguageManager::SetCurrentCountry(GZCountry country)
{
	cRZString tmp;

	if (country == kGZCountry_Default)
	{
		country = kGZCountry_UnitedStates;
	}

	mCountry = country;
	mLanguageUtil.SetCountry(mCountry);

	return true;
}

GZLanguage cRZLanguageManager::GetPrimaryLanguageForCountry(GZCountry country)
{
	if (country == kGZCountry_Default)
	{
		country = mCountry;
	}

	switch (country)
	{
	case kGZCountry_Argentina:     return kGZLanguage_Spanish;
	case kGZCountry_Australia:     return kGZLanguage_English_UK;
	case kGZCountry_Austria:       return kGZLanguage_German;
	case kGZCountry_Belgium:       return kGZLanguage_French_Belgian;
	case kGZCountry_Brazil:        return kGZLanguage_Portuguese_Brazilian;
	case kGZCountry_Bulgaria:      return kGZLanguage_Bulgarian;
	case kGZCountry_Canada:        return kGZLanguage_English;
	case kGZCountry_Chile:         return kGZLanguage_Spanish;
	case kGZCountry_China:         return kGZLanguage_Chinese_Simplified;
	case kGZCountry_Colombia:      return kGZLanguage_Spanish;
	case kGZCountry_Cuba:          return kGZLanguage_Spanish;
	case kGZCountry_CzechRepublic: return kGZLanguage_Czech;
	case kGZCountry_Denmark:       return kGZLanguage_Danish;
	case kGZCountry_Egypt:         return kGZLanguage_English;
	case kGZCountry_Finland:       return kGZLanguage_Finnish;
	case kGZCountry_Georgia:       return kGZLanguage_Russian;
	case kGZCountry_Germany:       return kGZLanguage_German;
	case kGZCountry_Greece:        return kGZLanguage_Greek;
	case kGZCountry_HongKong:      return kGZLanguage_Chinese_Traditional;
	case kGZCountry_Hungary:       return kGZLanguage_Hungarian;
	case kGZCountry_Iceland:       return kGZLanguage_Icelandic;
	case kGZCountry_India:         return kGZLanguage_English;
	case kGZCountry_Iran:
	case kGZCountry_Iraq:          return kGZLanguage_Arabic;
	case kGZCountry_Ireland:       return kGZLanguage_English_UK;
	case kGZCountry_Israel:        return kGZLanguage_Hebrew;
	case kGZCountry_Italy:         return kGZLanguage_Italian;
	case kGZCountry_Japan:         return kGZLanguage_Japanese;
	case kGZCountry_Korea:         return kGZLanguage_Korean;
	case kGZCountry_Mexico:        return kGZLanguage_Spanish_Mexican;
	case kGZCountry_Netherlands:   return kGZLanguage_Dutch;
	case kGZCountry_NewZealand:    return kGZLanguage_English_UK;
	case kGZCountry_Norway:        return kGZLanguage_Norwegian;
	case kGZCountry_Philippines:   return kGZLanguage_Tagalog;
	case kGZCountry_Poland:        return kGZLanguage_Polish;
	case kGZCountry_Portugal:      return kGZLanguage_Portuguese;
	case kGZCountry_Romania:       return kGZLanguage_Romanian;
	case kGZCountry_Russia:        return kGZLanguage_Russian;
	case kGZCountry_Singapore:     return kGZLanguage_Chinese_Simplified;
	case kGZCountry_Slovakia:      return kGZLanguage_Slovak;
	case kGZCountry_Slovenia:      return kGZLanguage_English;
	case kGZCountry_Spain:         return kGZLanguage_Spanish;
	case kGZCountry_Sweden:        return kGZLanguage_Swedish;
	case kGZCountry_Switzerland:   return kGZLanguage_English_UK;
	case kGZCountry_Syria:         return kGZLanguage_English;
	case kGZCountry_Taiwan:        return kGZLanguage_Chinese_Traditional;
	case kGZCountry_Thailand:      return kGZLanguage_Thai;
	case kGZCountry_Ukraine:       return kGZLanguage_Ukrainian;
	case kGZCountry_UnitedKingdom: return kGZLanguage_English_UK;
	case kGZCountry_UnitedStates:  return kGZLanguage_English;
	case kGZCountry_Vietnam:       return kGZLanguage_Vietnamese;
	case kGZCountry_Yugoslavia:    return kGZLanguage_Slovak;
	default:                       return kGZLanguage_Current;
	}
}

GZCountry cRZLanguageManager::GetDefaultCountryForLanguage(GZLanguage language)
{
	if (language == kGZLanguage_Current)
	{
		language = mLanguage;
	}

	switch (language)
	{
	case kGZLanguage_English:              return kGZCountry_UnitedStates;
	case kGZLanguage_English_UK:           return kGZCountry_UnitedKingdom;
	case kGZLanguage_French:               return kGZCountry_France;
	case kGZLanguage_German:               return kGZCountry_Germany;
	case kGZLanguage_Italian:              return kGZCountry_Italy;
	case kGZLanguage_Spanish:              return kGZCountry_Spain;
	case kGZLanguage_Dutch:                return kGZCountry_Netherlands;
	case kGZLanguage_Danish:               return kGZCountry_Denmark;
	case kGZLanguage_Swedish:              return kGZCountry_Sweden;
	case kGZLanguage_Norwegian:            return kGZCountry_Norway;
	case kGZLanguage_Finnish:              return kGZCountry_Finland;
	case kGZLanguage_Hebrew:               return kGZCountry_Israel;
	case kGZLanguage_Russian:              return kGZCountry_Russia;
	case kGZLanguage_Portuguese:           return kGZCountry_Portugal;
	case kGZLanguage_Japanese:             return kGZCountry_Japan;
	case kGZLanguage_Polish:               return kGZCountry_Poland;
	case kGZLanguage_Chinese_Simplified:   return kGZCountry_China;
	case kGZLanguage_Chinese_Traditional:  return kGZCountry_HongKong;
	case kGZLanguage_Thai:                 return kGZCountry_Thailand;
	case kGZLanguage_Korean:               return kGZCountry_Korea;
	case kGZLanguage_Hindi:                return kGZCountry_India;
	case kGZLanguage_Arabic:               return kGZCountry_Iran;
	case kGZLanguage_Bulgarian:            return kGZCountry_Bulgaria;
	case kGZLanguage_Cyrillic:             return kGZCountry_Russia;
	case kGZLanguage_Ukrainian:            return kGZCountry_Ukraine;
	case kGZLanguage_Czech:                return kGZCountry_CzechRepublic;
	case kGZLanguage_Greek:                return kGZCountry_Greece;
	case kGZLanguage_Hungarian:            return kGZCountry_Hungary;
	case kGZLanguage_Icelandic:            return kGZCountry_Iceland;
	case kGZLanguage_Romanian:             return kGZCountry_Romania;
	case kGZLanguage_Latin:                return kGZCountry_Italy;
	case kGZLanguage_Slovak:               return kGZCountry_Slovakia;
	case kGZLanguage_Albanian:             return kGZCountry_Albania;
	case kGZLanguage_Turkish:              return kGZCountry_Turkey;
	case kGZLanguage_Portuguese_Brazilian: return kGZCountry_Brazil;
	case kGZLanguage_French_Swiss:         return kGZCountry_Switzerland;
	case kGZLanguage_French_Canadian:      return kGZCountry_Canada;
	case kGZLanguage_French_Belgian:       return kGZCountry_Belgium;
	case kGZLanguage_German_Swiss:         return kGZCountry_Switzerland;
	case kGZLanguage_Italian_Swiss:        return kGZCountry_Switzerland;
	case kGZLanguage_Dutch_Belgian:        return kGZCountry_Belgium;
	case kGZLanguage_Spanish_Mexican:      return kGZCountry_Mexico;
	case kGZLanguage_Tagalog:              return kGZCountry_Philippines;
	case kGZLanguage_Vietnamese:           return kGZCountry_Vietnam;
	default:                               return kGZCountry_UnitedStates;
	}
}

GZCountry cRZLanguageManager::GetCurrentSystemCountry(void)
{
	return kGZCountry_Unknown;
}

bool cRZLanguageManager::CanSwitchToCountry(GZCountry country)
{
	return true;
}

bool cRZLanguageManager::GetCountryEnglishName(cIGZString& name, GZCountry country)
{
	if (country == kGZCountry_Default)
	{
		country = mCountry;
	}

	switch (country)
	{
	case kGZCountry_Albania:       name.FromChar("Albania"); return true;
	case kGZCountry_Argentina:     name.FromChar("Argentina"); return true;
	case kGZCountry_Australia:     name.FromChar("Australia"); return true;
	case kGZCountry_Austria:       name.FromChar("Austria"); return true;
	case kGZCountry_Belgium:       name.FromChar("Belgium"); return true;
	case kGZCountry_Brazil:        name.FromChar("Brazil"); return true;
	case kGZCountry_Bulgaria:      name.FromChar("Bulgaria"); return true;
	case kGZCountry_Canada:        name.FromChar("Canada"); return true;
	case kGZCountry_Chile:         name.FromChar("Chile"); return true;
	case kGZCountry_China:         name.FromChar("China"); return true;
	case kGZCountry_Colombia:      name.FromChar("Colombia"); return true;
	case kGZCountry_Cuba:          name.FromChar("Cuba"); return true;
	case kGZCountry_CzechRepublic: name.FromChar("Czech Republic"); return true;
	case kGZCountry_Denmark:       name.FromChar("Denmark"); return true;
	case kGZCountry_Egypt:         name.FromChar("Egypt"); return true;
	case kGZCountry_Finland:       name.FromChar("Finland"); return true;
	case kGZCountry_France:        name.FromChar("France"); return true;
	case kGZCountry_Georgia:       name.FromChar("Georgia"); return true;
	case kGZCountry_Germany:       name.FromChar("Germany"); return true;
	case kGZCountry_Greece:        name.FromChar("Greece"); return true;
	case kGZCountry_HolySee:       name.FromChar("Holy See"); return true;
	case kGZCountry_HongKong:      name.FromChar("Hong Kong"); return true;
	case kGZCountry_Hungary:       name.FromChar("Hungray"); return true; // FUTURE: actual typo in base game
	case kGZCountry_Iceland:       name.FromChar("Iceland"); return true;
	case kGZCountry_India:         name.FromChar("India"); return true;
	case kGZCountry_Iran:          name.FromChar("Iran"); return true;
	case kGZCountry_Iraq:          name.FromChar("Iraq"); return true;
	case kGZCountry_Ireland:       name.FromChar("Ireland"); return true;
	case kGZCountry_Israel:        name.FromChar("Israel"); return true;
	case kGZCountry_Italy:         name.FromChar("Italy"); return true;
	case kGZCountry_Japan:         name.FromChar("Japan"); return true;
	case kGZCountry_Korea:         name.FromChar("Korea"); return true;
	case kGZCountry_Mexico:        name.FromChar("Mexico"); return true;
	case kGZCountry_Netherlands:   name.FromChar("Netherlands"); return true;
	case kGZCountry_NewZealand:    name.FromChar("New Zealand"); return true;
	case kGZCountry_Norway:        name.FromChar("Norway"); return true;
	case kGZCountry_Philippines:   name.FromChar("Philippines"); return true;
	case kGZCountry_Poland:        name.FromChar("Poland"); return true;
	case kGZCountry_Portugal:      name.FromChar("Portugal"); return true;
	case kGZCountry_Romania:       name.FromChar("Romania"); return true;
	case kGZCountry_Russia:        name.FromChar("Russia"); return true;
	case kGZCountry_Singapore:     name.FromChar("Singapore"); return true;
	case kGZCountry_Slovakia:      name.FromChar("Slovakia"); return true;
	case kGZCountry_Slovenia:      name.FromChar("Slovenia"); return true;
	case kGZCountry_Spain:         name.FromChar("Spain"); return true;
	case kGZCountry_Sweden:        name.FromChar("Sweden"); return true;
	case kGZCountry_Switzerland:   name.FromChar("Switzerland"); return true;
	case kGZCountry_Syria:         name.FromChar("Syria"); return true;
	case kGZCountry_Taiwan:        name.FromChar("Taiwan"); return true;
	case kGZCountry_Thailand:      name.FromChar("Thailand"); return true;
	case kGZCountry_Turkey:        name.FromChar("Turkey"); return true;
	case kGZCountry_Ukraine:       name.FromChar("Ukraine"); return true;
	case kGZCountry_UnitedKingdom: name.FromChar("United Kingdom"); return true;
	case kGZCountry_UnitedStates:  name.FromChar("United States"); return true;
	case kGZCountry_Vietnam:       name.FromChar("Vietnam"); return true;
	case kGZCountry_Yugoslavia:    name.FromChar("Yugoslavia"); return true;
	default:                       name.FromChar("UnitedStates"); return false;
	}
}

bool cRZLanguageManager::GetCountryLocalName(cIGZString& name, GZCountry country)
{
	return GetCountryEnglishName(name, country);
}

bool cRZLanguageManager::GetCountryIDFromCountryEnglishName(cIGZString const& name, GZCountry& country)
{
	cRZString tmp;
	for (uint32_t i = 0; i <= kGZCountry_MaxLimit; i++)
	{
		if (!GetCountryEnglishName(tmp, (GZCountry)i))
		{
			continue;
		}

		if (mLanguageUtil.CompareStrings(name, tmp, false /* caseSensitive */) == 0)
		{
			country = (GZCountry)i;
			return true;
		}
	}

	country = kGZCountry_UnitedStates;
	return false;
}

bool cRZLanguageManager::GetCountryIDFromCountryLocalName(cIGZString const& name, GZCountry& country)
{
	cRZString tmp;
	for (uint32_t i = 0; i <= kGZCountry_MaxLimit; i++)
	{
		if (!GetCountryLocalName(tmp, (GZCountry)i))
		{
			continue;
		}

		if (mLanguageUtil.CompareStrings(name, tmp, false /* caseSensitive */) == 0)
		{
			country = (GZCountry)i;
			return true;
		}
	}

	country = kGZCountry_UnitedStates;
	return false;
}

cIGZLanguageUtility* cRZLanguageManager::GetLanguageUtility(GZLanguage language)
{
	if (language == kGZLanguage_Current)
	{
		language = mLanguage;
	}

	if (language == mLanguage)
	{
		return &mLanguageUtil;
	}

	return NULL;
}

cIGZLanguageUtility* cRZLanguageManager::GetNewLanguageUtility(GZLanguage language)
{
	cRZLanguageUtility* util = new cRZLanguageUtility();
	util->AddRef();
	util->SetLanguage(language);

	return util;
}

float cRZLanguageManager::GetExchangeRateForLocale(uint32_t locale)
{
	return 1.0f;
}

void cRZLanguageManager::SetExchangeRateForLocale(float rate, uint32_t locale)
{
}

bool cRZLanguageManager::ConvertMoneyFromBaseToLocale(int64_t baseAmount, int64_t& localizedAmount, uint32_t locale)
{
	localizedAmount = baseAmount;
	return true;
}

bool cRZLanguageManager::ConvertMoneyFromBaseToLocale(int32_t baseAmount, int32_t& localizedAmount, uint32_t locale)
{
	localizedAmount = baseAmount;
	return true;
}

bool cRZLanguageManager::ConvertMoneyFromLocaleToLocale(int64_t baseAmount, uint32_t fromLocale, int64_t& newAmount, uint32_t toLocale)
{
	newAmount = baseAmount;
	return true;
}

bool cRZLanguageManager::ConvertMoneyFromLocaleToLocale(int32_t baseAmount, uint32_t fromLocale, int32_t& newAmount, uint32_t toLocale)
{
	newAmount = baseAmount;
	return true;
}

void cRZLanguageManager::GetAllAvailableLanguagesIntoStringList(std::list<cRZString>& names)
{
	names.clear();

	uint32_t language = kGZLanguage_English;
	do
	{
		if (GetNextAvailableLanguage(language))
		{
			cRZString name;
			GetLanguageEnglishName(name, (GZLanguage)language);

			names.push_back(name);
		}
	}
	while (language <= kGZLanguage_MaxLimit);
}

void cRZLanguageManager::GetAllAvailableLanguagesIntoIntList(std::list<GZLanguage>& languages)
{
	languages.clear();

	for (std::set<GZLanguage>::iterator it = mAvailableLanguages.begin(); it != mAvailableLanguages.end(); ++it)
	{
		GZLanguage language = *it;
		languages.push_back(language);
	}
}