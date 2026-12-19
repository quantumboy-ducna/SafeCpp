/// <summary>
///		Legal & Licensing Information
/// </summary>
/// <remarks>
///		Required Notice: Copyright © 2026, Nguyễn Anh Đức (workofduc@gmail.com). All Rights Reserved.
///
///		DUAL-LICENSING MODEL:
///		This software is dual-licensed to accommodate both open-source development and proprietary commercial use.
///
///		OPEN-SOURCE TRACK (GPLv3):
///		This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
///
///		COMMERCIAL TRACK:
///		For commercial entities wishing to embed this software into proprietary, closed-source software, a separate commercial license is required. This grants the legal right to use the library without being bound by the GPLv3 copyleft requirements.
///
///		CONTACT:
///		For commercial licensing inquiries, pricing, or to obtain a proprietary license agreement, please contact: workofduc@gmail.com
/// </remarks>

/** Inclusion(s) of C++ standard library header file(s).**/
#include <string>
#include <string_view>

/** Inclusion(s) of project's C++ header file(s).**/
#include "SafeContextBase.h"
#include "SafeContextException.h"
#include "SafeNamespace.h"
#include "SafeString.h"

/** Inclusion(s) of the standard C++ namespace(s).**/
using namespace std;


/** Main code.**/

namespace Safe
{
	template<typename GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter>::SafeString() : SafeContextBase()
	{
		this->composedData = basic_string<GenericTypeOfCharacter>();
	};
	template<typename GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter>::SafeString(const GenericTypeOfCharacter* const characterPointer) : SafeContextBase()
	{
		if (characterPointer == nullptr)
		{
			this->composedData = basic_string<GenericTypeOfCharacter>();
		}
		else
		{
			this->composedData = basic_string<GenericTypeOfCharacter>(characterPointer);
		}
	};
	template<typename GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter>::SafeString(const basic_string<GenericTypeOfCharacter>& primitiveString) : SafeContextBase()
	{
		this->composedData = basic_string<GenericTypeOfCharacter>(primitiveString);
	};
	template<typename GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter>::SafeString(const SafeString<GenericTypeOfCharacter>& other) : SafeContextBase(static_cast<const SafeContextBase&>(other))
	{
		this->composedData = basic_string<GenericTypeOfCharacter>(other.composedData);
	};
	template<typename GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter>::SafeString(basic_string<GenericTypeOfCharacter>&& primitiveString) : SafeContextBase()
	{
		this->composedData = static_cast<basic_string<GenericTypeOfCharacter>&&>(primitiveString);
	};
	template<typename GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter>::SafeString(SafeString<GenericTypeOfCharacter>&& other) noexcept(false) : SafeContextBase(static_cast<SafeContextBase&&>(other))
	{
		this->composedData = static_cast<basic_string<GenericTypeOfCharacter>&&>(other.composedData);
	};
	template<typename GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter>::~SafeString() noexcept = default;

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>::SafeStringBuilder() : SafeContextBase()
	{
		this->composedData = basic_string<GenericTypeOfCharacter>();
	};
	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>::SafeStringBuilder(const basic_string<GenericTypeOfCharacter>& primitiveString) : SafeContextBase()
	{
		this->composedData = basic_string<GenericTypeOfCharacter>(primitiveString);
	};
	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>::SafeStringBuilder(const SafeString<GenericTypeOfCharacter>& string) : SafeContextBase()
	{
		this->composedData = basic_string<GenericTypeOfCharacter>(string.obtainPrimitiveString());
	};
	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>::SafeStringBuilder(const SafeStringBuilder<GenericTypeOfCharacter>& other) : SafeContextBase(static_cast<const SafeContextBase&>(other))
	{
		this->composedData = basic_string<GenericTypeOfCharacter>(other.composedData);
	};
	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>::SafeStringBuilder(basic_string<GenericTypeOfCharacter>&& primitiveString) : SafeContextBase()
	{
		this->composedData = static_cast<basic_string<GenericTypeOfCharacter>&&>(primitiveString);
	};
	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>::SafeStringBuilder(SafeStringBuilder<GenericTypeOfCharacter>&& other) noexcept(false) : SafeContextBase(static_cast<SafeContextBase&&>(other))
	{
		this->composedData = static_cast<basic_string<GenericTypeOfCharacter>&&>(other.composedData);
	};
	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>::~SafeStringBuilder() noexcept = default;


	template<typename GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter>& SafeString<GenericTypeOfCharacter>::operator=(const SafeString<GenericTypeOfCharacter>& other)
	{
		if (SafeContextBase::checkReferenceEquality(static_cast<const SafeContextBase&>(*this),static_cast<const SafeContextBase&>(other)) == false)
		{
			SafeContextBase::operator=(static_cast<const SafeString<GenericTypeOfCharacter>&>(other));
			this->composedData = basic_string<GenericTypeOfCharacter>(other.composedData);
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter>& SafeString<GenericTypeOfCharacter>::operator=(SafeString<GenericTypeOfCharacter>&& other) noexcept
	{
		if (SafeContextBase::checkReferenceEquality(static_cast<const SafeContextBase&>(*this),static_cast<const SafeContextBase&>(other)) == false)
		{
			SafeContextBase::operator=(static_cast<SafeString<GenericTypeOfCharacter>&&>(other));
			this->composedData = static_cast<basic_string<GenericTypeOfCharacter>&&>(other.composedData);
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> bool SafeString<GenericTypeOfCharacter>::operator==(const basic_string<GenericTypeOfCharacter>& data) const noexcept
	{
		return (this->composedData == data);
	};

	template<typename GenericTypeOfCharacter> bool SafeString<GenericTypeOfCharacter>::operator==(const basic_string_view<GenericTypeOfCharacter>& dataView) const noexcept
	{
		return (this->composedData == dataView);
	};

	template<typename GenericTypeOfCharacter> bool SafeString<GenericTypeOfCharacter>::operator==(const SafeString<GenericTypeOfCharacter>& other) const noexcept
	{
		return (this->composedData == other.composedData);
	};

	template<typename GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter>::operator+(const SafeString<GenericTypeOfCharacter>& other)
	{
		return SafeString<GenericTypeOfCharacter>(this->composedData + other.composedData);
	};

	template<typename GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter>::operator-(const SafeString<GenericTypeOfCharacter>& other)
	{
		const size_t position = (this->composedData).find(other.composedData);

		if (position != basic_string<GenericTypeOfCharacter>::npos)
		{
			basic_string<GenericTypeOfCharacter> composedResult = basic_string<GenericTypeOfCharacter>(this->composedData);
			composedResult.erase(position,(other.composedData).length());

			return SafeString<GenericTypeOfCharacter>(static_cast<basic_string<GenericTypeOfCharacter>&&>(composedResult));
		}
		else
		{
			throw SafeContextException("Can't subtract the substring provided by argument `other` from the current generic instance of `SafeString` as the latter one doesn't contain the former one!");
		}
	};

	template<typename GenericTypeOfCharacter> GenericTypeOfCharacter SafeString<GenericTypeOfCharacter>::operator[](const size_t& index) const
	{
		return (this->composedData).at(index);
	};

	template<typename GenericTypeOfCharacter> size_t SafeString<GenericTypeOfCharacter>::length() const noexcept
	{
		return (this->composedData).length();
	};

	template<typename GenericTypeOfCharacter> bool SafeString<GenericTypeOfCharacter>::empty() const noexcept
	{
		return ((this->composedData).empty() == true);
	};

	template<typename GenericTypeOfCharacter> GenericTypeOfCharacter SafeString<GenericTypeOfCharacter>::at(const size_t& index) const
	{
		return this->operator[](index);
	};

	template<typename GenericTypeOfCharacter> bool SafeString<GenericTypeOfCharacter>::contains(const SafeString<GenericTypeOfCharacter>& other) const
	{
		return (basic_string_view<GenericTypeOfCharacter>(this->composedData).find(basic_string_view<GenericTypeOfCharacter>(other.composedData)) != basic_string<GenericTypeOfCharacter>::npos);
	};

	template<typename GenericTypeOfCharacter> bool SafeString<GenericTypeOfCharacter>::compareSubstring(const size_t& startingIndex,const size_t& length,const std::basic_string<GenericTypeOfCharacter>& data) const
	{
		return (basic_string_view<GenericTypeOfCharacter>(this->composedData).substr(startingIndex,length) == data);
	};

	template<typename GenericTypeOfCharacter> bool SafeString<GenericTypeOfCharacter>::compareSubstring(const size_t& startingIndex,const size_t& length,const std::basic_string_view<GenericTypeOfCharacter>& dataView) const
	{
		return (basic_string_view<GenericTypeOfCharacter>(this->composedData).substr(startingIndex,length) == dataView);
	};

	template<typename GenericTypeOfCharacter> bool SafeString<GenericTypeOfCharacter>::compareSubstring(const size_t& startingIndex,const size_t& length,const SafeString<GenericTypeOfCharacter>& other) const
	{
		return (basic_string_view<GenericTypeOfCharacter>(this->composedData).substr(startingIndex,length) == other.obtainPrimitiveStringView());
	};

	template<typename GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter>::substr(const size_t& startingIndex,const size_t& count) const
	{
		const size_t length = (this->composedData).length();

		if ((startingIndex <= length) && (count <= (length - startingIndex)))
		{
			return SafeString<GenericTypeOfCharacter>((this->composedData).substr(startingIndex,count));
		}
		else
		{
			throw SafeContextException("Arguments `startingIndex`: " + to_string(startingIndex) + " and `count`: `" + to_string(count)  + "` are out of bound as the length of the current generic instance of `SafeString` is `" + to_string(this->length()) + "`!");
		}
	};

	template<typename GenericTypeOfCharacter> size_t SafeString<GenericTypeOfCharacter>::getFirstIndexOfCharacter(const GenericTypeOfCharacter character) const noexcept
	{
		return basic_string_view<GenericTypeOfCharacter>(this->composedData).find_first_of(character);
	};

	template<typename GenericTypeOfCharacter> size_t SafeString<GenericTypeOfCharacter>::getLastIndexOfCharacter(const GenericTypeOfCharacter character) const noexcept
	{
		return basic_string_view<GenericTypeOfCharacter>(this->composedData).find_last_of(character);
	};

	template<typename GenericTypeOfCharacter> size_t SafeString<GenericTypeOfCharacter>::findFirst(const SafeString<GenericTypeOfCharacter>& other) const noexcept
	{
		return basic_string_view<GenericTypeOfCharacter>(this->composedData).find(basic_string_view<GenericTypeOfCharacter>(other.composedData));
	};

	template<typename GenericTypeOfCharacter> size_t SafeString<GenericTypeOfCharacter>::findLast(const SafeString<GenericTypeOfCharacter>& other) const noexcept
	{
		return basic_string_view<GenericTypeOfCharacter>(this->composedData).rfind(basic_string_view<GenericTypeOfCharacter>(other.composedData));
	};

	template<typename GenericTypeOfCharacter> basic_string<GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter>::obtainPrimitiveString() const
	{
		return basic_string<GenericTypeOfCharacter>(this->composedData);
	};

	template<typename GenericTypeOfCharacter> basic_string_view<GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter>::obtainPrimitiveStringView() const noexcept
	{
		return basic_string_view<GenericTypeOfCharacter>(this->composedData);
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::operator=(const SafeStringBuilder<GenericTypeOfCharacter>& other)
	{
		if (SafeContextBase::checkReferenceEquality(static_cast<const SafeContextBase&>(*this),static_cast<const SafeContextBase&>(other)) == false)
		{
			SafeContextBase::operator=(static_cast<const SafeContextBase&>(other));
			this->composedData = basic_string<GenericTypeOfCharacter>(other.composedData);
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::operator=(SafeStringBuilder<GenericTypeOfCharacter>&& other) noexcept
	{
		if (SafeContextBase::checkReferenceEquality(static_cast<const SafeContextBase&>(*this),static_cast<const SafeContextBase&>(other)) == false)
		{
			SafeContextBase::operator=(static_cast<SafeContextBase&&>(other));
			this->composedData = static_cast<basic_string<GenericTypeOfCharacter>&&>(other.composedData);
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> bool SafeStringBuilder<GenericTypeOfCharacter>::operator==(const SafeStringBuilder<GenericTypeOfCharacter>& other) const noexcept
	{
		return (this->composedData == other.composedData);
	};

	template<typename GenericTypeOfCharacter> GenericTypeOfCharacter SafeStringBuilder<GenericTypeOfCharacter>::operator[](const size_t& index)
	{
		return (this->composedData).at(index);
	};

	template<typename GenericTypeOfCharacter> size_t SafeStringBuilder<GenericTypeOfCharacter>::length() const noexcept
	{
		return (this->composedData).length();
	};

	template<typename GenericTypeOfCharacter> bool SafeStringBuilder<GenericTypeOfCharacter>::empty() const noexcept
	{
		return ((this->composedData).empty() == true);
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::append(const GenericTypeOfCharacter character)
	{
		(this->composedData).push_back(character);

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::append(const GenericTypeOfCharacter* const primitiveCharacterPointer)
	{
		if (primitiveCharacterPointer != nullptr)
		{
			(this->composedData).append(primitiveCharacterPointer);
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::append(const basic_string<GenericTypeOfCharacter>& primitiveString)
	{
		(this->composedData).append(primitiveString);

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::append(const SafeString<GenericTypeOfCharacter>& string)
	{
		(this->composedData).append(string.obtainPrimitiveStringView());

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::insert(const size_t& index,const GenericTypeOfCharacter character)
	{
		(this->composedData).insert(index,1,character);

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::insert(const std::size_t& index,const GenericTypeOfCharacter* const primitiveCharacterPointer)
	{
		if (primitiveCharacterPointer != nullptr)
		{
			(this->composedData).insert(index,primitiveCharacterPointer);
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::insert(const size_t& index,const basic_string<GenericTypeOfCharacter>& primitiveString)
	{
		(this->composedData).insert(index,primitiveString);

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::insert(const std::size_t& index,const SafeString<GenericTypeOfCharacter>& string)
	{
		(this->composedData).insert(index,string.obtainPrimitiveStringView());

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::remove(const size_t& index,const size_t& count)
	{
		const std::size_t length = (this->composedData).length();

		if ((index > length) || (count > (length - index)))
		{
			throw SafeContextException("Arguments `index`: " + to_string(index) + " and `count`: `" + to_string(count) + "` are out of bound as the length of the current generic instance of `SafeStringBuilder` is `" + to_string(length) + "`!");
		}
		else
		{
			(this->composedData).erase(index,count);
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::remove(const GenericTypeOfCharacter character)
	{
		const size_t position = (this->composedData).find(character);

		if (position == basic_string<GenericTypeOfCharacter>::npos)
		{
			throw SafeContextException("Argument `character` doesn't contain the character founded in the current generic instance of `SafeStringBuilder`!");
		}
		else
		{
			(this->composedData).erase(position,1);
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::remove(const GenericTypeOfCharacter* const primitiveCharacterPointer)
	{
		if (primitiveCharacterPointer != nullptr)
		{
			const size_t position = (this->composedData).find(primitiveCharacterPointer);

			if (position == basic_string<GenericTypeOfCharacter>::npos)
			{
				throw SafeContextException("Argument `primitiveCharacterPointer` doesn't contain the substring founded in the current generic instance of `SafeStringBuilder`!");
			}
			else
			{
				(this->composedData).erase(position,basic_string_view<GenericTypeOfCharacter>(primitiveCharacterPointer).length());
			}
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::remove(const basic_string<GenericTypeOfCharacter>& primitiveString)
	{
		const size_t position = (this->composedData).find(primitiveString);

		if (position == basic_string<GenericTypeOfCharacter>::npos)
		{
			throw SafeContextException("Argument `primitiveString` doesn't contain the substring founded in the current generic instance of `SafeStringBuilder`!");
		}
		else
		{
			(this->composedData).erase(position,primitiveString.length());
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::remove(const SafeString<GenericTypeOfCharacter>& string)
	{
		const size_t position = (this->composedData).find(string.obtainPrimitiveStringView());

		if (position == basic_string<GenericTypeOfCharacter>::npos)
		{
			throw SafeContextException("Argument `string` doesn't contain the substring founded in the current generic instance of `SafeStringBuilder`!");
		}
		else
		{
			(this->composedData).erase(position,string.length());
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::replace(const std::size_t& index,const GenericTypeOfCharacter character)
	{
		const size_t length = (this->composedData).length();

		if (index < length)
		{
			(this->composedData)[index] = character;
		}
		else
		{
			throw SafeContextException("Arguments `index`: " + to_string(index) + "` is out of bound as the length of the current generic instance of `SafeStringBuilder` is `" + to_string(length) + "`!");
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::replace(const std::size_t& index,const std::size_t& count,const GenericTypeOfCharacter* const primitiveCharacterPointer)
	{
		if (primitiveCharacterPointer != nullptr)
		{
			const size_t length = (this->composedData).length();

			if ((index <= length) && (count <= (length - index)))
			{
				(this->composedData).replace(index,count,primitiveCharacterPointer);
			}
			else
			{
				throw SafeContextException("Arguments `index`: " + to_string(index) + " and `count`: `" + to_string(count) + "` are out of bound as the length of the current generic instance of `SafeStringBuilder` is `" + to_string(length) + "`!");
			}
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::replace(const size_t& index,const size_t& count,const basic_string<GenericTypeOfCharacter>& primitiveString)
	{
		const size_t length = (this->composedData).length();

		if ((index <= length) && (count <= (length - index)))
		{
			(this->composedData).replace(index,count,primitiveString);
		}
		else
		{
			throw SafeContextException("Arguments `index`: " + to_string(index) + " and `count`: `" + to_string(count) + "` are out of bound as the length of the current generic instance of `SafeStringBuilder` is `" + to_string(length) + "`!");
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>& SafeStringBuilder<GenericTypeOfCharacter>::replace(const std::size_t& index,const std::size_t& count,const SafeString<GenericTypeOfCharacter>& string)
	{
		const size_t length = (this->composedData).length();

		if ((index <= length) && (count <= (length - index)))
		{
			(this->composedData).replace(index,count,string.obtainPrimitiveStringView());
		}
		else
		{
			throw SafeContextException("Arguments `index`: " + to_string(index) + " and `count`: `" + to_string(count) + "` are out of bound as the length of the current generic instance of `SafeStringBuilder` is `" + to_string(length) + "`!");
		}

		return *this;
	};

	template<typename GenericTypeOfCharacter> void SafeStringBuilder<GenericTypeOfCharacter>::clear() noexcept
	{
		(this->composedData).clear();
	};

	template<typename GenericTypeOfCharacter> void SafeStringBuilder<GenericTypeOfCharacter>::reserve(const size_t& cardinality)
	{
		(this->composedData).reserve(cardinality);
	};

	template<typename GenericTypeOfCharacter> std::size_t SafeStringBuilder<GenericTypeOfCharacter>::capacity() const noexcept
	{
		return (this->composedData).capacity();
	};

	template<typename GenericTypeOfCharacter> void SafeStringBuilder<GenericTypeOfCharacter>::shrinkToFit()
	{
		(this->composedData).shrink_to_fit();
	};

	template<typename GenericTypeOfCharacter> SafeString<GenericTypeOfCharacter> SafeStringBuilder<GenericTypeOfCharacter>::toString()
	{
		return SafeString<GenericTypeOfCharacter>(static_cast<basic_string<GenericTypeOfCharacter>&&>(this->composedData));
	};

	template class CPP_SAFE_LIBRARY_TRADE SafeString<char>;
	template class CPP_SAFE_LIBRARY_TRADE SafeString<signed char>;
	template class CPP_SAFE_LIBRARY_TRADE SafeString<unsigned char>;
	template class CPP_SAFE_LIBRARY_TRADE SafeString<wchar_t>;
	template class CPP_SAFE_LIBRARY_TRADE SafeString<char8_t>;
	template class CPP_SAFE_LIBRARY_TRADE SafeString<char16_t>;
	template class CPP_SAFE_LIBRARY_TRADE SafeString<char32_t>;
	template class CPP_SAFE_LIBRARY_TRADE SafeStringBuilder<char>;
	template class CPP_SAFE_LIBRARY_TRADE SafeStringBuilder<signed char>;
	template class CPP_SAFE_LIBRARY_TRADE SafeStringBuilder<unsigned char>;
	template class CPP_SAFE_LIBRARY_TRADE SafeStringBuilder<wchar_t>;
	template class CPP_SAFE_LIBRARY_TRADE SafeStringBuilder<char8_t>;
	template class CPP_SAFE_LIBRARY_TRADE SafeStringBuilder<char16_t>;
	template class CPP_SAFE_LIBRARY_TRADE SafeStringBuilder<char32_t>;
};