#include "pch.h"
#include "ResourceRegenerator.h"
#include "ResourceConstants.h"
#include <functional>
#include <iomanip>
#include <map>
#include <sstream>

constexpr wchar_t upperLowerCaseAlphabet[] = L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

bool ResourceRegenerator::IsDialog(HWND hWindow)
{
	wchar_t windowClassName[256]{};
	
	return ::GetClassNameW(hWindow, windowClassName, _countof(windowClassName)) && (ResourceConstants::s_dialogClass == windowClassName);
}

const std::wstring ResourceRegenerator::GetAndEscapeWindowText(HWND hWnd)
{
	const int bufferLength = ::GetWindowTextLengthW(hWnd) + 1;

	std::vector<wchar_t> windowTextBuffer(bufferLength);
	const int textLength = ::GetWindowTextW(hWnd, windowTextBuffer.data(), bufferLength);
	const std::wstring windowText(windowTextBuffer.data(), textLength);

	std::wstring escapedText;
	for (const wchar_t c : windowText)
	{
		switch (c)
		{
		case L'"':  escapedText += L"\"\""; 
			break;
		case L'\\': escapedText += L"\\\\"; 
			break;
		case L'\n': escapedText += L"\\n";  
			break;
		case L'\r': escapedText += L"\\r";  
			break;
		case L'\t': escapedText += L"\\t";  
			break;
		default:    escapedText += c;       
			break;
		}
	}

	return escapedText;
}

const std::wstring ResourceRegenerator::GetControlClass(HWND hWnd)
{
	wchar_t className[256]{};
	GetClassNameW(hWnd, className, 256);
	return std::wstring(className);
}

std::wstring ResourceRegenerator::FormatControlId(int id)
{
	switch (id)
	{
	case -1:
	case 0xFFFF:
		return L"IDC_STATIC";
	case IDOK:
		return L"IDOK";
	case IDCANCEL:
		return L"IDCANCEL";
	default:
		return L"IDC_" + std::to_wstring(id);
	}
}

std::wstring ResourceRegenerator::JoinStrings(const std::vector<std::wstring>& strings, const std::wstring& joiner)
{
	std::wstring joined;
	for (const auto& string : strings)
	{
		if (!string.empty())
		{
			if (!joined.empty())
			{
				joined += joiner;
			}

			joined += string;
		}
	}

	return joined;
}

void ResourceRegenerator::WriteAndIndentControlElement(std::wstringstream& stream, const std::wstring& element)
{
	stream << L"    " << std::left << std::setw(16) << element;
}

void ResourceRegenerator::WriteElement(std::wstringstream& stream, const std::wstring& element, bool addComma/* = true*/)
{
	stream << element;
	if (addComma)
	{
		stream << L",";
	}
}

void ResourceRegenerator::WriteQuotedElement(std::wstringstream& stream, const std::wstring& element)
{
	WriteElement(stream, L"\"" + element + L"\"");
}

void ResourceRegenerator::WriteSizeElement(std::wstringstream& stream, const CRect& element, bool addComma/* = true*/)
{
	WriteElement(stream, std::to_wstring(element.left) + L"," + std::to_wstring(element.top) + L"," + std::to_wstring(element.Width()) + L"," + std::to_wstring(element.Height()), addComma);
}

void ResourceRegenerator::AppendStyles(std::wstringstream& stream, const std::wstring& style, const std::wstring& styleEx)
{
	if (!style.empty() || !styleEx.empty())
	{
		stream << L"," << (style.empty() ? L"0" : style);
	}
	if (!styleEx.empty())
	{
		stream << L"," << styleEx;
	}
}

void ResourceRegenerator::HandleDefaultStyles(const StylesMap& styleMap, DWORD& style, std::vector<std::wstring>& extractedStyles)
{
	for (const std::pair<DWORD, std::wstring>& styleToCheck : styleMap)
	{
		const DWORD styleFlag = styleToCheck.first;

		if (((style & styleFlag) == styleFlag) && ((style & styleFlag) != 0))
		{
			style = style & ~styleFlag;
		}
		else
		{
			extractedStyles.push_back(L"NOT " + styleToCheck.second);
		}
	}
}

void ResourceRegenerator::ExtractStyles(const StylesMap& styleMap, DWORD& style, std::vector<std::wstring>& extractedStyles)
{
	for (const std::pair<DWORD, std::wstring>& styleToCheck : styleMap)
	{
		const DWORD styleFlag = styleToCheck.first;

		if (((style & styleFlag) == styleFlag) && ((style & styleFlag) != 0))
		{
			style = style & ~styleFlag;

			extractedStyles.push_back(styleToCheck.second);
		}
	}
}

void ResourceRegenerator::RenderRemainingStyle(DWORD style, std::vector<std::wstring>& extractedStyles)
{
	if (style != 0)
	{
		std::wstringstream stream;
		stream << std::showbase << std::hex << style;
		extractedStyles.push_back(stream.str());
	}
}

std::wstring ResourceRegenerator::ExtractMaskedStyleAsString(DWORD& style, const DWORD typeMask, const StylesMap& typeMap)
{
	for (const std::pair<DWORD, std::wstring>& typeToCheck : typeMap)
	{
		if ((style & typeMask) == typeToCheck.first)
		{
			style &= ~typeMask;
			return typeToCheck.second;
		}
	}

	return std::wstring();
}

void ResourceRegenerator::RemoveImpliedDialogExStyles(DWORD style, DWORD& styleEx, const ImpliedStylesMap& rules)
{
	for (const auto& [whenStyle, impliedExStyle] : rules)
	{
		if ((style & whenStyle) == whenStyle)
		{
			styleEx &= ~impliedExStyle;
		}
	}
}

std::wstring ResourceRegenerator::ExtractAllStylesAsString(DWORD& style, const std::vector<StylesMap>& styleMaps, const std::vector<StylesMap>& defaultStyleMaps)
{
	std::vector<std::wstring> styles;

	for (const StylesMap& defaultStyleMap : defaultStyleMaps)
	{
		HandleDefaultStyles(defaultStyleMap, style, styles);
	}
	for (const StylesMap& styleMap : styleMaps)
	{
		ExtractStyles(styleMap, style, styles);
	}
	RenderRemainingStyle(style, styles);
	std::wstring styleAsString = JoinStrings(styles, ResourceConstants::s_styleCombiner);
	return styleAsString;
}

SIZE ResourceRegenerator::GetDefaultAverageCharacterSize()
{
	CDC dc;
	dc.CreateCompatibleDC(nullptr);

	const CSize size = dc.GetTextExtent(CString(upperLowerCaseAlphabet));

	const int averageCharacterWidth = ((size.cx / 26) + 1) / 2;
	const int averageCharacterHeight = size.cy;

	return { averageCharacterWidth,  averageCharacterHeight };
}

SIZE ResourceRegenerator::GetAverageCharacterSizeForFont(HFONT font)
{
	if (!font)
	{
		return GetDefaultAverageCharacterSize();
	}

	CDC dc;
	dc.CreateCompatibleDC(nullptr);
	if (!dc)
	{
		return GetDefaultAverageCharacterSize();
	}

	const HGDIOBJ oldFont = dc.SelectObject(font);
	if (!oldFont)
	{
		dc.DeleteDC();
		return GetDefaultAverageCharacterSize();
	}

	const CSize size =dc.GetTextExtent(CString(upperLowerCaseAlphabet));
	if ((size.cx == 0) || (size.cy == 0))
	{
		dc.SelectObject(oldFont);
		dc.DeleteDC();
		return GetDefaultAverageCharacterSize();
	}

	dc.SelectObject(oldFont);
	dc.DeleteDC();

	const int averageCharacterWidth = ((size.cx / 26) + 1) / 2;
	const int averageCharacterHeight = size.cy;

	return { averageCharacterWidth,  averageCharacterHeight};
}

HFONT ResourceRegenerator::GetDialogFont(HWND hDialog)
{
	HFONT font = reinterpret_cast<HFONT>(::SendMessageW(hDialog, WM_GETFONT, 0, 0));

	if (!font)
	{
		return nullptr;
	}

	LOGFONTW logFont{};
	if (::GetObject(font, sizeof(logFont), &logFont) == 0)
	{
		return nullptr;
	}

	const HFONT newFont = CreateFontIndirect(&logFont);
	return newFont;
}

void ResourceRegenerator::PixelsToDialogUnits(const CSize& characterSize, SIZE pixels, SIZE& dlu)
{
	dlu.cx = ::MulDiv(pixels.cx, 4, characterSize.cx);
	dlu.cy = ::MulDiv(pixels.cy, 8, characterSize.cy);
}

void ResourceRegenerator::PixelsToDialogUnits(const CSize& characterSize, RECT pixels, RECT& dlu)
{
	dlu.left = ::MulDiv(pixels.left, 4, characterSize.cx);
	dlu.top = ::MulDiv(pixels.top, 8, characterSize.cy);
	dlu.right = ::MulDiv(pixels.right, 4, characterSize.cx);
	dlu.bottom = ::MulDiv(pixels.bottom, 8, characterSize.cy);
}

CRect ResourceRegenerator::GetRectInDialogUnits(HWND hDialog, HWND hChild, const CSize& characterSize)
{
	RECT rect {};
	::GetWindowRect(hChild, &rect);
	::ScreenToClient(hDialog, reinterpret_cast<POINT*>(&rect.left));
	::ScreenToClient(hDialog, reinterpret_cast<POINT*>(&rect.right));

	CRect dlu;
	PixelsToDialogUnits(characterSize, rect, dlu);

	return dlu;
}

const HWND ResourceRegenerator::GetControlDialog(HWND hControl)
{
	HWND hParent = hControl;

	do
	{
		if (IsDialog(hParent))
		{
			return hParent;
		}

		hParent = GetParent(hParent);
	}
	while (hParent != 0);

	return 0;
}

BOOL CALLBACK ResourceRegenerator::EnumChildProc(HWND hChild, LPARAM lParam)
{
	std::function<void(HWND)>& addChildWndToVector = *reinterpret_cast<std::function<void(HWND)> *>(lParam);

	addChildWndToVector(hChild);

	return TRUE;
}

std::wstring ResourceRegenerator::GenerateResourceLineForChildControl(HWND hDialog, HWND hChild, const CSize& characterSize)
{
	const std::wstring className = GetControlClass(hChild);

	if (ResourceConstants::s_buttonClass == className)
	{
		return GenerateResourceLineForButton(hDialog, hChild, characterSize);
	}
	else if (ResourceConstants::s_editClass == className)
	{
		return GenerateResourceLineForEdit(hDialog, hChild, characterSize);
	}
	else if (ResourceConstants::s_staticClass == className)
	{
		return GenerateResourceLineForStatic(hDialog, hChild, characterSize);
	}
	else
	{
		return GenerateResourceLineForGenericChildControl(hDialog, hChild, characterSize);
	}
}

std::wstring ResourceRegenerator::GenerateResourceLineForButton(HWND hDialog, HWND hChild, const CSize& characterSize)
{
	// Sample button resource lines
	// DEFPUSHBUTTON   "OK",IDOK,113,41,50,14,WS_GROUP
    // DEFPUSHBUTTON   "OK",IDOK,374,207,50,14
    // PUSHBUTTON      "Cancel",IDCANCEL,432,207,50,14
    // PUSHBUTTON      "Click and Drag to Capture",IDC_CAPTUREBUTTON,6,6,50,41,BS_ICON
	// LTEXT           "ResourceCapture, Version 1.0",IDC_STATIC,42,14,114,8,SS_NOPREFIX
	int ctrlID = GetDlgCtrlID(hChild);
	const CRect dlu = GetRectInDialogUnits(hDialog, hChild, characterSize);

	DWORD style = GetWindowLong(hChild, GWL_STYLE);
	const std::wstring typeAsString = ExtractMaskedStyleAsString(style, BS_TYPEMASK, ResourceConstants::ButtonTypes);
	const std::wstring styleAsString = ExtractAllStylesAsString(style, { ResourceConstants::ButtonStyles, ResourceConstants::CommonWindowStyles }, { ResourceConstants::DefaultCommonWindowStyles });

	DWORD styleEx = GetWindowLong(hChild, GWL_EXSTYLE);
	std::wstring styleExAsString = ExtractAllStylesAsString(styleEx, { ResourceConstants::ExtendedWindowStyles }, { ResourceConstants::DefaultExtendedWindowStyles });

	const std::wstring windowText= GetAndEscapeWindowText(hChild);

	std::wstringstream stream;
	if (!typeAsString.empty())
	{
		WriteAndIndentControlElement(stream, typeAsString);
		WriteQuotedElement(stream, windowText);
		WriteElement(stream, FormatControlId(ctrlID));
		WriteSizeElement(stream, dlu, false);
		AppendStyles(stream, styleAsString, styleExAsString);
	}
	else
	{
		const std::wstring className = GetControlClass(hChild);

		WriteAndIndentControlElement(stream, L"CONTROL");
		WriteQuotedElement(stream, windowText);
		WriteElement(stream, FormatControlId(ctrlID));
		WriteQuotedElement(stream, className);
		WriteElement(stream, styleAsString.empty() ? L"0" : styleAsString);
		WriteSizeElement(stream, dlu, !styleExAsString.empty());
		if (!styleExAsString.empty())
		{
			WriteElement(stream, styleExAsString, false);
		}
	}

	return stream.str();
}

std::wstring ResourceRegenerator::GenerateResourceLineForEdit(HWND hDialog, HWND hChild, const CSize& characterSize)
{
	// Sample EDITTEXT resource line
	// EDITTEXT         IDC_RESOURCEOUTPUT, 7, 49, 475, 153, ES_MULTILINE | ES_AUTOHSCROLL | ES_READONLY | WS_VSCROLL | WS_HSCROLL
	int ctrlID = GetDlgCtrlID(hChild);
	const CRect dlu = GetRectInDialogUnits(hDialog, hChild, characterSize);

	DWORD style = GetWindowLong(hChild, GWL_STYLE);
	const std::wstring styleAsString = ExtractAllStylesAsString(style, { ResourceConstants::EditStyles, ResourceConstants::CommonWindowStyles }, { ResourceConstants::DefaultCommonWindowStyles });

	DWORD styleEx = GetWindowLong(hChild, GWL_EXSTYLE);
	std::wstring styleExAsString = ExtractAllStylesAsString(styleEx, { ResourceConstants::ExtendedWindowStyles }, { ResourceConstants::DefaultExtendedWindowStyles });

	std::wstringstream stream;
	WriteAndIndentControlElement(stream, L"tEDITTEXT");
	WriteElement(stream, FormatControlId(ctrlID));
	WriteSizeElement(stream, dlu, false);
	AppendStyles(stream, styleAsString, styleExAsString);

	return stream.str();
}

std::wstring ResourceRegenerator::GenerateResourceLineForStatic(HWND hDialog, HWND hChild, const CSize& characterSize)
{
	// Sample ICON resource lines
	// ICON            IDR_MAINFRAME,IDC_STATIC,14,14,21,20
	// LTEXT           "ResourceCapture, Version 1.0",IDC_STATIC,42,14,114,8,SS_NOPREFIX
	// LTEXT           "Copyright (C) 2026",IDC_STATIC,42,26,114,8
	// LTEXT           "Click on the button to the left and drag the crosshairs to the dialog you wish to generate a RESOURCE structure for. \n\nNote that the dialog must be a Win32 dialog created from a RESOURCE structure.", IDC_STATIC, 60, 7, 422, 40

	int ctrlID = GetDlgCtrlID(hChild);

	DWORD style = GetWindowLong(hChild, GWL_STYLE);
	const bool isIcon = (style & SS_TYPEMASK) == SS_ICON;

	const std::wstring typeAsString = ExtractMaskedStyleAsString(style, SS_TYPEMASK, ResourceConstants::StaticNamedTypes);
	const std::wstring ellipsisAsString = ExtractMaskedStyleAsString(style, SS_ELLIPSISMASK, ResourceConstants::StaticEllipsis);
	const std::wstring controlTypeAsString = ExtractMaskedStyleAsString(style, SS_TYPEMASK, ResourceConstants::StaticControlTypes);
	const std::wstring styleAsString = ExtractAllStylesAsString(style, { ResourceConstants::StaticStyles, ResourceConstants::CommonWindowStyles }, { ResourceConstants::DefaultCommonWindowStyles });
	const std::wstring combinedStyleAsString = JoinStrings({ controlTypeAsString, styleAsString, ellipsisAsString }, ResourceConstants::s_styleCombiner);

	DWORD styleEx = GetWindowLong(hChild, GWL_EXSTYLE);
	const std::wstring styleExAsString = ExtractAllStylesAsString(styleEx, { ResourceConstants::ExtendedWindowStyles }, { ResourceConstants::DefaultExtendedWindowStyles });

	const CRect dlu = GetRectInDialogUnits(hDialog, hChild, characterSize);

	std::wstringstream stream;
	if (isIcon)
	{
		// TODO: This is a hack, we don't have the resource ID for the icon so substitute 0
		int iconResourceID = 0;
		WriteAndIndentControlElement(stream, typeAsString);
		WriteElement(stream, std::to_wstring(iconResourceID));
		WriteElement(stream, FormatControlId(ctrlID));
		WriteSizeElement(stream, dlu, false);
		AppendStyles(stream, combinedStyleAsString, styleExAsString);
	}
	else
	{
		const std::wstring windowText = GetAndEscapeWindowText(hChild);

		if (!typeAsString.empty())
		{
			WriteAndIndentControlElement(stream, typeAsString);
			WriteQuotedElement(stream, windowText);
			WriteElement(stream, FormatControlId(ctrlID));
			WriteSizeElement(stream, dlu, false);
			AppendStyles(stream, combinedStyleAsString, styleExAsString);	
		}
		else
		{
			const std::wstring className = GetControlClass(hChild);

			WriteAndIndentControlElement(stream, L"CONTROL");
			WriteQuotedElement(stream, windowText);
			WriteElement(stream, FormatControlId(ctrlID));
			WriteQuotedElement(stream, className);
			WriteElement(stream, combinedStyleAsString.empty() ? L"0" : combinedStyleAsString);
			WriteSizeElement(stream, dlu, !styleExAsString.empty());
			if (!styleExAsString.empty())
			{
				WriteElement(stream, styleExAsString, false);
			}
		}
	}

	return stream.str();
}

std::wstring ResourceRegenerator::GenerateResourceLineForGenericChildControl(HWND hDialog, HWND hChild, const CSize& characterSize)
{ 
	int ctrlID = GetDlgCtrlID(hChild);

	const std::wstring className = GetControlClass(hChild);
	const std::wstring windowText = GetAndEscapeWindowText(hChild);

	DWORD style = GetWindowLong(hChild, GWL_STYLE);
	const std::wstring styleAsString = ExtractAllStylesAsString(style, { ResourceConstants::CommonWindowStyles }, { ResourceConstants::DefaultCommonWindowStyles });

	DWORD styleEx = GetWindowLong(hChild, GWL_EXSTYLE);
	const std::wstring styleExAsString = ExtractAllStylesAsString(styleEx, { ResourceConstants::ExtendedWindowStyles }, { ResourceConstants::DefaultExtendedWindowStyles });

	const CRect dlu = GetRectInDialogUnits(hDialog, hChild, characterSize);

	std::wstringstream stream;
	WriteAndIndentControlElement(stream, L"CONTROL");
	WriteQuotedElement(stream, windowText);
	WriteElement(stream, FormatControlId(ctrlID));
	WriteQuotedElement(stream, className);
	WriteElement(stream, styleAsString.empty() ? L"0" : styleAsString);
	WriteSizeElement(stream, dlu, !styleExAsString.empty());
	if (!styleExAsString.empty())
	{
		WriteElement(stream, styleExAsString, false);
	}

	return stream.str();
}

std::wstring ResourceRegenerator::GenerateResourceHeaderForDialog(HWND hDialog, HFONT font, const CSize& characterSize)
{
	std::vector<std::wstring> resourceHeaderSections;

	{
		// DIALOGEX
		CRect rect;
		::GetClientRect(hDialog, &rect);
		CSize dlus;
		PixelsToDialogUnits(characterSize, rect.Size(), dlus);

		std::wstringstream stream;
		stream << L"IDD_XXXXXX DIALOGEX 0, 0, " << dlus.cx << L", " << dlus.cy;
		resourceHeaderSections.push_back(stream.str());
	}

	// Style
	{
		DWORD style = GetWindowLong(hDialog, GWL_STYLE);
		const std::wstring styleAsString = ExtractAllStylesAsString(style, { ResourceConstants::CommonWindowStyles, ResourceConstants::DialogStyles }, { ResourceConstants::DefaultDialogStyles });

		std::wstringstream stream;
		stream << L"STYLE " << styleAsString;
		resourceHeaderSections.push_back(stream.str());
	}

	{
		// Ex Style
		const DWORD style = GetWindowLong(hDialog, GWL_STYLE);
		DWORD styleEx = GetWindowLong(hDialog, GWL_EXSTYLE);
		RemoveImpliedDialogExStyles(style, styleEx, ResourceConstants::DialogImpliedExStyles);
		const std::wstring styleExAsString = ExtractAllStylesAsString(styleEx, { ResourceConstants::ExtendedWindowStyles }, { });

		if (!styleExAsString.empty())
		{
			std::wstringstream stream;
			stream << L"EXSTYLE " << styleExAsString;
			resourceHeaderSections.push_back(stream.str());
		}
	}

	{
		// Caption
		const std::wstring windowText = GetAndEscapeWindowText(hDialog);

		std::wstringstream stream;
		stream << L"CAPTION \"" << windowText << "\"";
		resourceHeaderSections.push_back(stream.str());
	}

	// Font
	if (font)
	{
		LOGFONTW lf{};
		if (::GetObject(font, sizeof(lf), &lf) != 0)
		{
			const HDC dc = ::GetDC(nullptr);
			int pointSize = -MulDiv(lf.lfHeight, 72, GetDeviceCaps(dc, LOGPIXELSY));
			ReleaseDC(nullptr, dc);

			// FW_NORMAL font weight is default, i.e. FW_DONTCARE
			if (lf.lfWeight == FW_NORMAL)
			{
				lf.lfWeight = FW_DONTCARE;
			}
			// ANSI_CHARSET charset is default i.e. DEFAULT_CHARSET
			if (lf.lfCharSet == ANSI_CHARSET)
			{
				lf.lfCharSet = DEFAULT_CHARSET;
			}

			std::wstringstream stream;
			stream << L"FONT " << pointSize << " \"" << lf.lfFaceName << "\", " << lf.lfWeight << ", " << static_cast<unsigned int>(lf.lfItalic) << ", " << std::showbase << std::hex << static_cast<unsigned int>(lf.lfCharSet);
			resourceHeaderSections.push_back(stream.str());
		}
	}

	{
		std::wstringstream stream;
		stream << L"BEGIN";
		resourceHeaderSections.push_back(stream.str());
	}

	const std::wstring resource = JoinStrings(resourceHeaderSections, ResourceConstants::s_lineSeparator);

	return resource;
}

std::wstring ResourceRegenerator::GenerateResourceFooterForDialog(HWND hDialog)
{
	return L"END";
}


std::wstring ResourceRegenerator::GenerateResourceFromHwnd(HWND hWnd)
{
	const HWND hDialog = GetControlDialog(hWnd);

	if (!hDialog)
	{
		return std::wstring();
	}

	std::vector<HWND> childWindows;
	std::function<void(HWND)> addChildWndToVector = [&childWindows, hDialog] (HWND hChild) { if (::GetParent(hChild) == hDialog) { childWindows.push_back(hChild); } };
	EnumChildWindows(hDialog, EnumChildProc, reinterpret_cast<LPARAM>(&addChildWndToVector));

	CFont font;
	const HFONT dlgFont = GetDialogFont(hDialog);
	if (dlgFont)
	{
		font.Attach(dlgFont);
	}
	const CSize characterSize = GetAverageCharacterSizeForFont(font);

	std::vector<std::wstring> resourceSections;

	resourceSections.push_back(GenerateResourceHeaderForDialog(hDialog, font, characterSize));

	for (HWND hChildWnd : childWindows)
	{
		resourceSections.push_back(GenerateResourceLineForChildControl(hDialog, hChildWnd, characterSize));
	}

	resourceSections.push_back(GenerateResourceFooterForDialog(hDialog));

	const std::wstring resource = JoinStrings(resourceSections, ResourceConstants::s_lineSeparator);

	return resource;
}

