#pragma once

#include "ResourceConstants.h"

#include <map>
#include <string>
#include <vector>

class ResourceRegenerator
{
public:
	std::wstring GenerateResourceFromHwnd(HWND hWnd);
private:
	static bool IsDialog(HWND hWindow);
	static const HWND GetControlDialog(HWND hControl);

	static const std::wstring GetAndEscapeWindowText(HWND hWnd);
	static const std::wstring GetControlClass(HWND hWnd);
	static std::wstring FormatControlId(int id);

	static std::wstring GenerateResourceHeaderForDialog(HWND hDialog, HFONT font, const CSize& characterSize);
	static std::wstring GenerateResourceFooterForDialog(HWND hDialog);
	static std::wstring GenerateResourceLineForChildControl(HWND hDialog, HWND hChild, const CSize& characterSize);
	static std::wstring GenerateResourceLineForGenericChildControl(HWND hDialog, HWND hChild, const CSize& characterSize);
	static std::wstring GenerateResourceLineForButton(HWND hDialog, HWND hChild, const CSize& characterSize);
	static std::wstring GenerateResourceLineForEdit(HWND hDialog, HWND hChild, const CSize& characterSize);
	static std::wstring GenerateResourceLineForStatic(HWND hDialog, HWND hChild, const CSize& characterSize);

	static BOOL CALLBACK EnumChildProc(HWND hChild, LPARAM lParam);

	static std::wstring JoinStrings(const std::vector<std::wstring>& strings, const std::wstring& joiner);
	static void AppendStyles(std::wstringstream& stream, const std::wstring& style, const std::wstring& styleEx);
	static void WriteAndIndentControlElement(std::wstringstream& stream, const std::wstring& element);
	static void WriteElement(std::wstringstream& stream, const std::wstring& element, bool addComma = true);
	static void WriteQuotedElement(std::wstringstream& stream, const std::wstring& element);
	static void WriteSizeElement(std::wstringstream& stream, const CRect& element, bool addComma = true);

	static void ExtractStyles(const StylesMap& styleMap, DWORD& style, std::vector<std::wstring>& extractedStyles);
	static std::wstring ExtractAllStylesAsString(DWORD& style, const std::vector<StylesMap>& styleMaps, const std::vector<StylesMap>& defaultStyleMaps);
	static void HandleDefaultStyles(const StylesMap& styleMap, DWORD& style, std::vector<std::wstring>& extractedStyles);
	static std::wstring ExtractMaskedStyleAsString(DWORD& style, const DWORD typeMask, const StylesMap& typeMap);
	static void RemoveImpliedDialogExStyles(DWORD style, DWORD& styleEx, const ImpliedStylesMap& rules);

	static void RenderRemainingStyle(DWORD style, std::vector<std::wstring>& extractedStyles);

	static HFONT GetDialogFont(HWND hDialog);
	static SIZE GetAverageCharacterSizeForFont(HFONT font);
	static SIZE GetDefaultAverageCharacterSize();

	static void PixelsToDialogUnits(const CSize& characterSize, SIZE pixels, SIZE& dlu);
	static void PixelsToDialogUnits(const CSize& characterSize, RECT pixels, RECT& dlu);

	static CRect GetRectInDialogUnits(HWND hDialog, HWND hChild, const CSize& characterSize);
};