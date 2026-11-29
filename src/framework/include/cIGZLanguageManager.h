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
#include <list>
#include "cIGZLanguageUtility.h"
#include "cRZString.h"

static const GZIID GZIID_cIGZLanguageManager = 0x0054B7D5;

class cIGZLanguageManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;

	virtual void AddAvailableLanguage(GZLanguage language) = 0;
	virtual void RemoveAvailableLanguage(GZLanguage language) = 0;

	virtual GZLanguage GetCurrentLanguage() = 0;
	virtual bool SetCurrentLanguage(GZLanguage language) = 0;
	virtual bool CanSwitchToLanguage(GZLanguage language) = 0;

	virtual uint32_t GetCurrentSystemLanguage() = 0;
	virtual uint32_t GetSystemLanguageFromLanguage(GZLanguage language) = 0;
	virtual GZLanguage GetLanguageFromSystemLanguage(uint32_t systemLanguage) = 0;

	virtual bool GetLanguageRuntimeLibraryName(cIGZString& name, GZLanguage language) = 0;
	virtual bool GetNextAvailableLanguage(uint32_t& language) = 0;

	virtual bool GetLanguageDirectoryName(cIGZString& name, GZLanguage language) = 0;
	virtual bool GetLanguageEnglishName(cIGZString& name, GZLanguage language) = 0;
	virtual bool GetLanguageLocalName(cIGZString& name, GZLanguage language) = 0;

	virtual bool GetLanguageIDFromLanguageEnglishName(cIGZString const& name, GZLanguage& language) = 0;
	virtual bool GetLanguageIDFromLanguageLocalName(cIGZString const& name, GZLanguage& language) = 0;
	virtual bool GetLanguageIDFromEitherEnglishOrLocalName(cIGZString& name, GZLanguage& language) = 0;

	virtual bool GetLanguageEnglishNameFromLanguageID(cIGZString& name, GZLanguage language) = 0;
	virtual bool GetLanguageLocalNameFromLanguageID(cIGZString& name, GZLanguage language) = 0;

	virtual uint32_t GetLanguageIDAlias(GZLanguage language) = 0;

	virtual bool GetISO639LanguageCodeFromLanguageID(cIGZString& code, GZLanguage language) = 0;
	virtual bool GetISO639LanguageIDFromLanguageCode(cIGZString const& code, GZLanguage& language) = 0;

	virtual bool GetISO3166CountryCodeFromCountryID(cIGZString& code, GZCountry country) = 0;
	virtual bool GetISO3166CountryIDFromCountryCode(cIGZString const& code, GZCountry& country) = 0;

	virtual GZCountry GetCurrentCountry() = 0;
	virtual bool SetCurrentCountry(GZCountry country) = 0;

	virtual GZLanguage GetPrimaryLanguageForCountry(GZCountry country) = 0;
	virtual GZCountry GetDefaultCountryForLanguage(GZLanguage language) = 0;

	virtual GZCountry GetCurrentSystemCountry(void) = 0;
	virtual bool CanSwitchToCountry(GZCountry country) = 0;

	virtual bool GetCountryEnglishName(cIGZString& name, GZCountry country) = 0;
	virtual bool GetCountryLocalName(cIGZString& name, GZCountry country) = 0;

	virtual bool GetCountryIDFromCountryEnglishName(cIGZString const& name, GZCountry& country) = 0;
	virtual bool GetCountryIDFromCountryLocalName(cIGZString const& name, GZCountry& country) = 0;

	virtual cIGZLanguageUtility* GetLanguageUtility(GZLanguage language) = 0;
	virtual cIGZLanguageUtility* GetNewLanguageUtility(GZLanguage language) = 0;

	virtual float GetExchangeRateForLocale(uint32_t locale) = 0;
	virtual void SetExchangeRateForLocale(float rate, uint32_t locale) = 0;

	virtual bool ConvertMoneyFromBaseToLocale(int64_t baseAmount, int64_t& localizedAmount, uint32_t locale) = 0;
	virtual bool ConvertMoneyFromBaseToLocale(int32_t baseAmount, int32_t& localizedAmount, uint32_t locale) = 0;

	virtual bool ConvertMoneyFromLocaleToLocale(int64_t baseAmount, uint32_t fromLocale, int64_t& newAmount, uint32_t toLocale) = 0;
	virtual bool ConvertMoneyFromLocaleToLocale(int32_t baseAmount, uint32_t fromLocale, int32_t& newAmount, uint32_t toLocale) = 0;

	virtual void GetAllAvailableLanguagesIntoStringList(std::list<cRZString>& names) = 0;
	virtual void GetAllAvailableLanguagesIntoIntList(std::list<GZLanguage>& languages) = 0;
};