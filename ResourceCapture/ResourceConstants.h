#pragma once

#include <string>
#include <vector>

typedef std::vector<std::pair<DWORD, std::wstring>> StylesMap;
typedef std::vector<DWORD> StylesVector;
typedef std::vector<std::pair<DWORD, DWORD>> ImpliedStylesMap;

class ResourceConstants
{
private:
	~ResourceConstants();
public:
	const static StylesMap CommonWindowStyles;
	const static StylesMap DefaultCommonWindowStyles;

	const static StylesMap ExtendedWindowStyles;
	const static StylesMap DefaultExtendedWindowStyles;

	const static StylesMap EditStyles;

	const static StylesMap StaticStyles;
	const static StylesMap StaticControlTypes;
	const static StylesMap StaticNamedTypes;
	const static StylesMap StaticEllipsis;

	const static StylesMap ButtonStyles;
	const static StylesMap ButtonTypes;

	const static StylesMap DialogStyles;
	const static StylesMap DefaultDialogStyles;
	const static ImpliedStylesMap DialogImpliedExStyles;

	const static std::wstring s_dialogClass;
	const static std::wstring s_buttonClass;
	const static std::wstring s_editClass;
	const static std::wstring s_staticClass;

	const static std::wstring s_lineSeparator;
	const static std::wstring s_styleCombiner;
};
