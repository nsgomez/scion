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

#pragma once
#include <set>
#include "cIGZLanguageManager.h"
#include "cRZLanguageUtility.h"
#include "cRZSystemService.h"

static const GZGUID RZSRVID_cRZLanguageManager = 0x441E5070;

class cRZLanguageManager : public cIGZLanguageManager, public cRZSystemService
{
public:
	cRZLanguageManager();
	virtual ~cRZLanguageManager();

public:
	virtual bool QueryInterface(GZIID iid, void** outPtr);

public:
	virtual bool Init();
	virtual bool Shutdown();

	virtual void AddAvailableLanguage(GZLanguage language);
	virtual void RemoveAvailableLanguage(GZLanguage language);

	virtual GZLanguage GetCurrentLanguage();
	virtual bool SetCurrentLanguage(GZLanguage language);
	virtual bool CanSwitchToLanguage(GZLanguage language);

	virtual uint32_t GetCurrentSystemLanguage();
	virtual uint32_t GetSystemLanguageFromLanguage(GZLanguage language);
	virtual GZLanguage GetLanguageFromSystemLanguage(uint32_t systemLanguage);

	virtual bool GetLanguageRuntimeLibraryName(cIGZString& name, GZLanguage language);
	virtual bool GetNextAvailableLanguage(uint32_t& language);

	virtual bool GetLanguageDirectoryName(cIGZString& name, GZLanguage language);
	virtual bool GetLanguageEnglishName(cIGZString& name, GZLanguage language);
	virtual bool GetLanguageLocalName(cIGZString& name, GZLanguage language);

	virtual bool GetLanguageIDFromLanguageEnglishName(cIGZString const& name, GZLanguage& language);
	virtual bool GetLanguageIDFromLanguageLocalName(cIGZString const& name, GZLanguage& language);
	virtual bool GetLanguageIDFromEitherEnglishOrLocalName(cIGZString& name, GZLanguage& language);

	virtual bool GetLanguageEnglishNameFromLanguageID(cIGZString& name, GZLanguage language);
	virtual bool GetLanguageLocalNameFromLanguageID(cIGZString& name, GZLanguage language);

	virtual uint32_t GetLanguageIDAlias(GZLanguage language);

	virtual bool GetISO639LanguageCodeFromLanguageID(cIGZString& code, GZLanguage language);
	virtual bool GetISO639LanguageIDFromLanguageCode(cIGZString const& code, GZLanguage& language);

	virtual bool GetISO3166CountryCodeFromCountryID(cIGZString& code, GZCountry country);
	virtual bool GetISO3166CountryIDFromCountryCode(cIGZString const& code, GZCountry& country);

	virtual GZCountry GetCurrentCountry();
	virtual bool SetCurrentCountry(GZCountry country);

	virtual GZLanguage GetPrimaryLanguageForCountry(GZCountry country);
	virtual GZCountry GetDefaultCountryForLanguage(GZLanguage language);

	virtual GZCountry GetCurrentSystemCountry(void);
	virtual bool CanSwitchToCountry(GZCountry country);

	virtual bool GetCountryEnglishName(cIGZString& name, GZCountry country);
	virtual bool GetCountryLocalName(cIGZString& name, GZCountry country);

	virtual bool GetCountryIDFromCountryEnglishName(cIGZString const& name, GZCountry& country);
	virtual bool GetCountryIDFromCountryLocalName(cIGZString const& name, GZCountry& country);

	virtual cIGZLanguageUtility* GetLanguageUtility(GZLanguage language);
	virtual cIGZLanguageUtility* GetNewLanguageUtility(GZLanguage language);

	virtual float GetExchangeRateForLocale(uint32_t locale);
	virtual void SetExchangeRateForLocale(float rate, uint32_t locale);

	virtual bool ConvertMoneyFromBaseToLocale(int64_t baseAmount, int64_t& localizedAmount, uint32_t locale);
	virtual bool ConvertMoneyFromBaseToLocale(int32_t baseAmount, int32_t& localizedAmount, uint32_t locale);

	virtual bool ConvertMoneyFromLocaleToLocale(int64_t baseAmount, uint32_t fromLocale, int64_t& newAmount, uint32_t toLocale);
	virtual bool ConvertMoneyFromLocaleToLocale(int32_t baseAmount, uint32_t fromLocale, int32_t& newAmount, uint32_t toLocale);

	virtual void GetAllAvailableLanguagesIntoStringList(std::list<cRZString>& names);
	virtual void GetAllAvailableLanguagesIntoIntList(std::list<GZLanguage>& languages);

protected:
	uint32_t mUnused;
	std::set<GZLanguage> mAvailableLanguages;
	GZLanguage mLanguage;
	GZCountry mCountry;
	cRZLanguageUtility mLanguageUtil;
};