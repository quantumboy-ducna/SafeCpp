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

#pragma once

/** Inclusion(s) of C++ standard library header file(s).**/
#include <string>
#include <string_view>

/** Inclusion(s) of project's C++ header file(s).**/
#include "SafeContextBase.h"


/** Main code.**/

/// <summary>
///		C++ namespace: `Safe`.
/// </summary>
namespace Safe
{
	/// <summary>
	///		C++ class template: `SafeString`.
	/// </summary>
	/// <typeparam name="GenericTypeOfCharacter"></typeparam>
	template<typename GenericTypeOfCharacter> class SafeString final : public SafeContextBase
	{
	private:
		std::basic_string<GenericTypeOfCharacter> composedData;

	public:
		/// <summary>
		///		Constructor of `SafeString`.
		/// </summary>
		explicit SafeString();

		/// <summary>
		///		Constructor of `SafeString`.
		/// </summary>
		/// <param name="characterPointer"></param>
		SafeString(const GenericTypeOfCharacter* const characterPointer);

		/// <summary>
		///		Constructor of `SafeString`.
		/// </summary>
		/// <param name="primitiveString"></param>
		SafeString(const std::basic_string<GenericTypeOfCharacter>& primitiveString);

		/// <summary>
		///		Copy constructor of `SafeString`.
		/// </summary>
		/// <param name="other"></param>
		SafeString(const SafeString<GenericTypeOfCharacter>& other);

		/// <summary>
		///		Move constructor of `SafeString`.
		/// </summary>
		/// <param name="primitiveString"></param>
		SafeString(std::basic_string<GenericTypeOfCharacter>&& primitiveString);

		/// <summary>
		///		Move constructor of `SafeString`.
		/// </summary>
		/// <param name="other"></param>
		SafeString(SafeString<GenericTypeOfCharacter>&& other) noexcept(false);

		/// <summary>
		///		Destructor of `SafeString`.
		/// </summary>
		virtual ~SafeString() noexcept override;

		/// <summary>
		///		dynamic
		///		operator=
		/// </summary>
		/// <param name="other"></param>
		/// <returns>SafeString&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		SafeString<GenericTypeOfCharacter>& operator=(const SafeString<GenericTypeOfCharacter>& other);

		/// <summary>
		///		dynamic
		///		noexcept
		///		operator=
		/// </summary>
		/// <param name="other"></param>
		/// <returns>SafeString&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		SafeString<GenericTypeOfCharacter>& operator=(SafeString<GenericTypeOfCharacter>&& other) noexcept;

		/// <summary>
		///		dynamic
		///		noexcept
		///		operator==
		/// </summary>
		/// <param name="data"></param>
		/// <returns>bool</returns>
		bool operator==(const std::basic_string<GenericTypeOfCharacter>& data) const noexcept;

		/// <summary>
		///		dynamic
		///		noexcept
		///		operator==
		/// </summary>
		/// <param name="dataView"></param>
		/// <returns>bool</returns>
		bool operator==(const std::basic_string_view<GenericTypeOfCharacter>& dataView) const noexcept;

		/// <summary>
		///		dynamic
		///		noexcept
		///		operator==
		/// </summary>
		/// <param name="other"></param>
		/// <returns>bool</returns>
		bool operator==(const SafeString<GenericTypeOfCharacter>& other) const noexcept;

		/// <summary>
		///		dynamic
		///		operator+
		/// </summary>
		/// <param name="other"></param>
		/// <returns>SafeString&lt;GenericTypeOfCharacter&gt;</returns>
		SafeString<GenericTypeOfCharacter> operator+(const SafeString<GenericTypeOfCharacter>& other);

		/// <summary>
		///		dynamic
		///		operator-
		/// </summary>
		/// <param name="other"></param>
		/// <returns>SafeString&lt;GenericTypeOfCharacter&gt;</returns>
		/// <exception cref="SafeContextException"/>
		SafeString<GenericTypeOfCharacter> operator-(const SafeString<GenericTypeOfCharacter>& other);

		/// <summary>
		///		dynamic
		///		operator[]
		/// </summary>
		/// <param name="index"></param>
		/// <returns>GenericTypeOfCharacter</returns>
		/// <exception cref="SafeContextException"/>
		GenericTypeOfCharacter operator[](const std::size_t& index) const;

		/// <summary>
		///		dynamic
		///		noexcept
		/// </summary>
		/// <returns>size_t</returns>
		std::size_t length() const noexcept;

		/// <summary>
		///		dynamic
		///		noexcept
		/// </summary>
		/// <returns>bool</returns>
		bool empty() const noexcept;

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="index"></param>
		/// <returns>GenericTypeOfCharacter</returns>
		GenericTypeOfCharacter at(const std::size_t& index) const;

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="other"></param>
		/// <returns>bool</returns>
		bool contains(const SafeString<GenericTypeOfCharacter>& other) const;

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="startingIndex"></param>
		/// <param name="length"></param>
		/// <param name="data"></param>
		/// <returns>bool</returns>
		bool compareSubstring(const std::size_t& startingIndex,const std::size_t& length,const std::basic_string<GenericTypeOfCharacter>& data) const;

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="startingIndex"></param>
		/// <param name="length"></param>
		/// <param name="dataView"></param>
		/// <returns>bool</returns>
		bool compareSubstring(const std::size_t& startingIndex,const std::size_t& length,const std::basic_string_view<GenericTypeOfCharacter>& dataView) const;

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="startingIndex"></param>
		/// <param name="length"></param>
		/// <param name="other"></param>
		/// <returns>bool</returns>
		bool compareSubstring(const std::size_t& startingIndex,const std::size_t& length,const SafeString<GenericTypeOfCharacter>& other) const;

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="startingIndex"></param>
		/// <param name="count"></param>
		/// <returns>SafeString&lt;GenericTypeOfCharacter&gt;</returns>
		/// <exception cref="SafeContextException"/>
		SafeString<GenericTypeOfCharacter> substr(const std::size_t& startingIndex,const std::size_t& count) const;

		/// <summary>
		///		dynamic
		///		noexcept
		/// </summary>
		/// <param name="character"></param>
		/// <returns>size_t</returns>
		std::size_t getFirstIndexOfCharacter(const GenericTypeOfCharacter character) const noexcept;

		/// <summary>
		///		dynamic
		///		noexcept
		/// </summary>
		/// <param name="character"></param>
		/// <returns>size_t</returns>
		std::size_t getLastIndexOfCharacter(const GenericTypeOfCharacter character) const noexcept;

		/// <summary>
		///		dynamic
		///		noexcept
		/// </summary>
		/// <param name="other"></param>
		/// <returns>size_t</returns>
		std::size_t findFirst(const SafeString<GenericTypeOfCharacter>& other) const noexcept;

		/// <summary>
		///		dynamic
		///		noexcept
		/// </summary>
		/// <param name="other"></param>
		/// <returns>size_t</returns>
		std::size_t findLast(const SafeString<GenericTypeOfCharacter>& other) const noexcept;

		/// <summary>
		///		dynamic
		/// </summary>
		/// <returns>basic_string&lt;GenericTypeOfCharacter&gt;</returns>
		std::basic_string<GenericTypeOfCharacter> obtainPrimitiveString() const;

		/// <summary>
		///		dynamic
		///		noexcept
		/// </summary>
		/// <returns>basic_string_view&lt;GenericTypeOfCharacter&gt;</returns>
		std::basic_string_view<GenericTypeOfCharacter> obtainPrimitiveStringView() const noexcept;
	};

	/// <summary>
	///		C++ class template: `SafeStringBuilder`.
	/// </summary>
	/// <typeparam name="GenericTypeOfCharacter"></typeparam>
	template<typename GenericTypeOfCharacter> class SafeStringBuilder final : public SafeContextBase
	{
	private:
		std::basic_string<GenericTypeOfCharacter> composedData;

	public:
		/// <summary>
		///		Constructor of `SafeStringBuilder`.
		/// </summary>
		explicit SafeStringBuilder();

		/// <summary>
		///		Constructor of `SafeStringBuilder`.
		/// </summary>
		/// <param name="primitiveString"></param>
		explicit SafeStringBuilder(const std::basic_string<GenericTypeOfCharacter>& primitiveString);

		/// <summary>
		///		Constructor of `SafeStringBuilder`.
		/// </summary>
		/// <param name="string"></param>
		explicit SafeStringBuilder(const SafeString<GenericTypeOfCharacter>& string);

		/// <summary>
		///		Copy constructor of `SafeStringBuilder`.
		/// </summary>
		/// <param name="other"></param>
		SafeStringBuilder(const SafeStringBuilder<GenericTypeOfCharacter>& other);

		/// <summary>
		///		Move constructor of `SafeStringBuilder`.
		/// </summary>
		/// <param name="primitiveString"></param>
		explicit SafeStringBuilder(std::basic_string<GenericTypeOfCharacter>&& primitiveString);

		/// <summary>
		///		Move constructor of `SafeStringBuilder`.
		/// </summary>
		/// <param name="other"></param>
		SafeStringBuilder(SafeStringBuilder<GenericTypeOfCharacter>&& other) noexcept(false);

		/// <summary>
		///		Destructor of `SafeStringBuilder`.
		/// </summary>
		virtual ~SafeStringBuilder() noexcept override;

		/// <summary>
		///		dynamic
		///		operator=
		/// </summary>
		/// <param name="other"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		SafeStringBuilder<GenericTypeOfCharacter>& operator=(const SafeStringBuilder<GenericTypeOfCharacter>& other);

		/// <summary>
		///		dynamic
		///		noexcept
		///		operator=
		/// </summary>
		/// <param name="other"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		SafeStringBuilder<GenericTypeOfCharacter>& operator=(SafeStringBuilder<GenericTypeOfCharacter>&& other) noexcept;

		/// <summary>
		///		dynamic
		///		noexcept
		///		operator==
		/// </summary>
		/// <param name="other"></param>
		/// <returns>bool</returns>
		bool operator==(const SafeStringBuilder<GenericTypeOfCharacter>& other) const noexcept;

		/// <summary>
		///		dynamic
		///		operator[]
		/// </summary>
		/// <param name="index"></param>
		/// <returns>GenericTypeOfCharacter</returns>
		GenericTypeOfCharacter operator[](const std::size_t& index);

		/// <summary>
		///		dynamic
		///		noexcept
		/// </summary>
		/// <returns>size_t</returns>
		std::size_t length() const noexcept;

		/// <summary>
		///		dynamic
		///		noexcept
		/// </summary>
		/// <returns>bool</returns>
		bool empty() const noexcept;

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="character"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		SafeStringBuilder<GenericTypeOfCharacter>& append(const GenericTypeOfCharacter character);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="primitiveCharacterPointer"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		SafeStringBuilder<GenericTypeOfCharacter>& append(const GenericTypeOfCharacter* const primitiveCharacterPointer);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="primitiveString"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		SafeStringBuilder<GenericTypeOfCharacter>& append(const std::basic_string<GenericTypeOfCharacter>& primitiveString);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="string"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		SafeStringBuilder<GenericTypeOfCharacter>& append(const SafeString<GenericTypeOfCharacter>& string);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="index"></param>
		/// <param name="character"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		SafeStringBuilder<GenericTypeOfCharacter>& insert(const std::size_t& index,const GenericTypeOfCharacter character);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="index"></param>
		/// <param name="primitiveCharacterPointer"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		SafeStringBuilder<GenericTypeOfCharacter>& insert(const std::size_t& index,const GenericTypeOfCharacter* const primitiveCharacterPointer);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="index"></param>
		/// <param name="primitiveString"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		SafeStringBuilder<GenericTypeOfCharacter>& insert(const std::size_t& index,const std::basic_string<GenericTypeOfCharacter>& primitiveString);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="index"></param>
		/// <param name="string"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		SafeStringBuilder<GenericTypeOfCharacter>& insert(const std::size_t& index,const SafeString<GenericTypeOfCharacter>& string);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="index"></param>
		/// <param name="count"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		/// <exception cref="SafeContextException"/>
		SafeStringBuilder<GenericTypeOfCharacter>& remove(const std::size_t& index,const std::size_t& count);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="character"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		/// <exception cref="SafeContextException"/>
		SafeStringBuilder<GenericTypeOfCharacter>& remove(const GenericTypeOfCharacter character);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="primitiveCharacterPointer"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		/// <exception cref="SafeContextException"/>
		SafeStringBuilder<GenericTypeOfCharacter>& remove(const GenericTypeOfCharacter* const primitiveCharacterPointer);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="primitiveString"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		/// <exception cref="SafeContextException"/>
		SafeStringBuilder<GenericTypeOfCharacter>& remove(const std::basic_string<GenericTypeOfCharacter>& primitiveString);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="string"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		/// <exception cref="SafeContextException"/>
		SafeStringBuilder<GenericTypeOfCharacter>& remove(const SafeString<GenericTypeOfCharacter>& string);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="index"></param>
		/// <param name="character"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		/// <exception cref="SafeContextException"/>
		SafeStringBuilder<GenericTypeOfCharacter>& replace(const std::size_t& index,const GenericTypeOfCharacter character);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="index"></param>
		/// <param name="count"></param>
		/// <param name="primitiveCharacterPointer"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		/// <exception cref="SafeContextException"/>
		SafeStringBuilder<GenericTypeOfCharacter>& replace(const std::size_t& index,const std::size_t& count,const GenericTypeOfCharacter* const primitiveCharacterPointer);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="index"></param>
		/// <param name="count"></param>
		/// <param name="primitiveString"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		/// <exception cref="SafeContextException"/>
		SafeStringBuilder<GenericTypeOfCharacter>& replace(const std::size_t& index,const std::size_t& count,const std::basic_string<GenericTypeOfCharacter>& primitiveString);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="index"></param>
		/// <param name="count"></param>
		/// <param name="string"></param>
		/// <returns>SafeStringBuilder&lt;GenericTypeOfCharacter&gt;&amp;</returns>
		/// <exception cref="SafeContextException"/>
		SafeStringBuilder<GenericTypeOfCharacter>& replace(const std::size_t& index,const std::size_t& count,const SafeString<GenericTypeOfCharacter>& string);

		/// <summary>
		///		dynamic
		///		noexcept
		/// </summary>
		/// <returns>void</returns>
		void clear() noexcept;

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="cardinality"></param>
		/// <returns>void</returns>
		void reserve(const std::size_t& cardinality);

		/// <summary>
		///		dynamic
		///		noexcept
		/// </summary>
		/// <returns>size_t</returns>
		std::size_t capacity() const noexcept;

		/// <summary>
		///		dynamic
		/// </summary>
		/// <returns>void</returns>
		void shrinkToFit();

		/// <summary>
		///		dynamic
		/// </summary>
		/// <returns>SafeString&lt;GenericTypeOfCharacter&gt;</returns>
		SafeString<GenericTypeOfCharacter> toString();
	};
};