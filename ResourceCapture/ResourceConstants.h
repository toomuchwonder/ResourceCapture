#pragma once

#include <map>
#include <string>
#include <vector>

typedef std::map<DWORD, std::wstring> StylesMap;
typedef std::vector<DWORD> StylesVector;

class ResourceConstants
{
private:
	~ResourceConstants();
public:
	const static StylesMap CommonWindowStyles;
	const static StylesMap ExtendedWindowStyles;
	const static StylesMap DialogStyles;
	const static StylesMap EditStyles;

	const static StylesMap StaticStyles;
	const static StylesMap StaticControlTypes;
	const static StylesMap StaticNamedTypes;
	const static StylesMap StaticEllipsis;

	const static StylesMap ButtonStyles;
	const static StylesMap ButtonTypes;

	const static StylesMap CommonDefaultWindowStyles;
	const static StylesMap ExtendedDefaultWindowStyles;

	const static std::wstring s_dialogClass;
	const static std::wstring s_buttonClass;
	const static std::wstring s_editClass;
	const static std::wstring s_staticClass;

	const static std::wstring s_lineSeparator;
	const static std::wstring s_styleCombiner;
};
