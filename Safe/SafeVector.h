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
#include <algorithm>
#include <initializer_list>
#include <string>
#include <type_traits>
#include <vector>

/** Inclusion(s) of project's C++ header file(s).**/
#include "SafeContextBase.h"
#include "SafeContextException.h"


/** Main code.**/

/// <summary>
///		C++ namespace: `Safe`.
/// </summary>
namespace Safe
{
	/// <summary>
	///		C++ class template: `SafeVector`.
	/// </summary>
	/// <typeparam name="GenericTypeOfSafeContextDerivative"></typeparam>
	template<typename GenericTypeOfSafeContextDerivative> class SafeVector final : public Safe::SafeContextBase
	{
	private:
		std::vector<GenericTypeOfSafeContextDerivative> composedData;


		/// <summary>
		///		static
		///		inline
		/// </summary>
		/// <param name="index"></param>
		/// <param name="cardinality"></param>
		/// <returns>void</returns>
		/// <exception cref="SafeContextException"/>
		[[noreturn]] static inline void throwOutOfBoundException(const std::size_t& index,const std::size_t& cardinality) noexcept(false)
		{
			throw SafeContextException("Argument `index` is out of bound: `" + std::to_string(index) + "` while the cardinality is `" + std::to_string(cardinality) + "`!");
		};

	public:
		static_assert((std::is_base_of<SafeContextBase,GenericTypeOfSafeContextDerivative>::value == true),"`GenericTypeOfSafeContextDerivative` must be a type inherited from `SafeContextBase`!");
		static_assert((std::is_pointer<GenericTypeOfSafeContextDerivative>::value == false),"`GenericTypeOfSafeContextDerivative` can't be a pointer type!");
		static_assert((std::is_default_constructible<GenericTypeOfSafeContextDerivative>::value == true),"`GenericTypeOfSafeContextDerivative` must be a type having a default constructor!");
		static_assert((std::is_copy_constructible<GenericTypeOfSafeContextDerivative>::value == true),"`GenericTypeOfSafeContextDerivative` must be a type having a copy constructor!");
		static_assert((std::is_move_constructible<GenericTypeOfSafeContextDerivative>::value == true),"`GenericTypeOfSafeContextDerivative` must be a type having a move constructor!");
		static_assert((std::is_copy_assignable<GenericTypeOfSafeContextDerivative>::value == true),"`GenericTypeOfSafeContextDerivative` must be a type having a copy assignment operator!");
		static_assert((std::is_move_assignable<GenericTypeOfSafeContextDerivative>::value == true),"`GenericTypeOfSafeContextDerivative` must be a type having a move assignment operator!");


		/// <summary>
		///		C++ functional pointer type: `ElementInspector`.
		/// </summary>
		/// <param name="element"></param>
		/// <returns>void</returns>
		typedef void (*ElementInspector)(const GenericTypeOfSafeContextDerivative& element);

		/// <summary>
		///		C++ functional pointer type: `ElementMutator`.
		/// </summary>
		/// <param name="elementReference"></param>
		/// <returns>void</returns>
		typedef void (*ElementMutator)(GenericTypeOfSafeContextDerivative& elementReference);


		/// <summary>
		///		Constructor of `SafeVector`.
		/// </summary>
		inline SafeVector() noexcept : SafeContextBase()
		{
			this->composedData = std::vector<GenericTypeOfSafeContextDerivative>();
		};

		/// <summary>
		///		Constructor of `SafeVector`.
		/// </summary>
		/// <param name="initialCapacity"></param>
		inline SafeVector(const std::size_t& initialCapacity) noexcept : SafeContextBase()
		{
			this->composedData = std::vector<GenericTypeOfSafeContextDerivative>();
			(this->composedData).reserve(initialCapacity);
		};

		/// <summary>
		///		Copy constructor of `SafeVector`.
		/// </summary>
		/// <param name="other"></param>
		inline SafeVector(const SafeVector<GenericTypeOfSafeContextDerivative>& other) : SafeContextBase(static_cast<const SafeContextBase&>(other))
		{
			this->composedData = std::vector<GenericTypeOfSafeContextDerivative>(other.composedData);
		};

		/// <summary>
		///		Move constructor of `SafeVector`.
		/// </summary>
		/// <param name="primitiveVector"></param>
		inline SafeVector(std::vector<GenericTypeOfSafeContextDerivative>&& primitiveVector) noexcept : SafeContextBase()
		{
			this->composedData = static_cast<std::vector<GenericTypeOfSafeContextDerivative>&&>(primitiveVector);
		};

		/// <summary>
		///		Move constructor of `SafeVector`.
		/// </summary>
		/// <param name="other"></param>
		inline SafeVector(SafeVector<GenericTypeOfSafeContextDerivative>&& other) noexcept : SafeContextBase(static_cast<SafeContextBase&&>(other))
		{
			this->composedData = static_cast<std::vector<GenericTypeOfSafeContextDerivative>&&>(other.composedData);
		};

		/// <summary>
		///		Destructor of `SafeVector`.
		/// </summary>
		inline virtual ~SafeVector() noexcept override = default;

		/// <summary>
		///		dynamic
		///		inline
		///		operator=
		/// </summary>
		/// <param name="other"></param>
		/// <returns>SafeVector&lt;GenericTypeOfSafeContextDerivative&gt;&amp;</returns>
		inline SafeVector<GenericTypeOfSafeContextDerivative>& operator=(const SafeVector<GenericTypeOfSafeContextDerivative>& other)
		{
			if (SafeContextBase::checkReferenceEquality(static_cast<const SafeContextBase&>(*this),static_cast<const SafeContextBase&>(other)) == false)
			{
				SafeContextBase::operator=(static_cast<const SafeContextBase&>(other));
				this->composedData = std::vector<GenericTypeOfSafeContextDerivative>(other.composedData);
			}

			return *this;
		};

		/// <summary>
		///		dynamic
		///		inline
		///		noexcept
		///		operator=
		/// </summary>
		/// <param name="other"></param>
		/// <returns>SafeVector&lt;GenericTypeOfSafeContextDerivative&gt;&amp;</returns>
		inline SafeVector<GenericTypeOfSafeContextDerivative>& operator=(SafeVector<GenericTypeOfSafeContextDerivative>&& other) noexcept
		{
			if (SafeContextBase::checkReferenceEquality(static_cast<const SafeContextBase&>(*this),static_cast<const SafeContextBase&>(other)) == false)
			{
				SafeContextBase::operator=(static_cast<SafeContextBase&&>(other));
				this->composedData = static_cast<std::vector<GenericTypeOfSafeContextDerivative>&&>(other.composedData);
			}

			return *this;
		};

		/// <summary>
		///		dynamic
		///		inline
		///		operator==
		/// </summary>
		/// <param name="other"></param>
		/// <returns>bool</returns>
		inline bool operator==(const SafeVector<GenericTypeOfSafeContextDerivative>& other) const
		{
			return (this->composedData == other.composedData);
		};

		/// <summary>
		///		dynamic
		///		inline
		///		operator[]
		/// </summary>
		/// <param name="index"></param>
		/// <returns>GenericTypeOfSafeContextDerivative</returns>
		inline GenericTypeOfSafeContextDerivative operator[](const std::size_t& index) const
		{
			if (index >= (this->composedData).size())
			{
				SafeVector<GenericTypeOfSafeContextDerivative>::throwOutOfBoundException(index,(this->composedData).size());
			}
			else
			{
				return (this->composedData)[index];
			}
		};

		/// <summary>
		///		dynamic
		///		inlne
		///		noexcept
		/// </summary>
		/// <returns>size_t</returns>
		inline std::size_t size() const noexcept
		{
			return (this->composedData).size();
		};

		/// <summary>
		///		dynamic
		///		inline
		///		noexcept
		/// </summary>
		/// <returns>size_t</returns>
		inline std::size_t maxSize() const noexcept
		{
			return (this->composedData).max_size();
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="index"></param>
		/// <returns>GenericTypeOfSafeContextDerivative</returns>
		inline GenericTypeOfSafeContextDerivative at(const std::size_t& index) const
		{
			return this->operator[](index);
		};

		/// <summary>
		///		dynamic
		///		inline
		///		noexcept
		/// </summary>
		/// <returns>bool</returns>
		inline bool empty() const noexcept
		{
			return ((this->composedData).empty() == true);
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="element"></param>
		/// <returns>size_t</returns>
		inline std::size_t find(const GenericTypeOfSafeContextDerivative& element) const
		{
			return (std::find<std::vector<GenericTypeOfSafeContextDerivative>::const_iterator,GenericTypeOfSafeContextDerivative>((this->composedData).begin(),(this->composedData).end(),element) - (this->composedData).begin());
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="element"></param>
		/// <returns>bool</returns>
		inline bool contains(const GenericTypeOfSafeContextDerivative& element) const
		{
			return (std::find<std::vector<GenericTypeOfSafeContextDerivative>::const_iterator,GenericTypeOfSafeContextDerivative>((this->composedData).begin(),(this->composedData).end(),element) != (this->composedData).end());
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="index"></param>
		/// <returns>GenericTypeOfSafeContextDerivative</returns>
		inline GenericTypeOfSafeContextDerivative getElement(const std::size_t& index)
		{
			if (index >= (this->composedData).size())
			{
				SafeVector<GenericTypeOfSafeContextDerivative>::throwOutOfBoundException(index,(this->composedData).size());
			}
			else
			{
				return (this->composedData)[index];
			}
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="index"></param>
		/// <param name="element"></param>
		/// <returns>void</returns>
		inline void setElement(const std::size_t& index,const GenericTypeOfSafeContextDerivative& element)
		{
			if (index >= (this->composedData).size())
			{
				SafeVector<GenericTypeOfSafeContextDerivative>::throwOutOfBoundException(index,(this->composedData).size());
			}
			else
			{
				(this->composedData)[index] = element;
			}
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="element"></param>
		/// <returns>void</returns>
		inline void pushBack(const GenericTypeOfSafeContextDerivative& element)
		{
			(this->composedData).push_back(element);
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="count"></param>
		/// <param name="element"></param>
		/// <returns>void</returns>
		inline void assign(const std::size_t& count,const GenericTypeOfSafeContextDerivative& element)
		{
			(this->composedData).assign(count,element);
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="initializerList"></param>
		/// <returns>void</returns>
		inline void assign(const std::initializer_list<GenericTypeOfSafeContextDerivative>& initializerList)
		{
			(this->composedData).assign(initializerList);
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="primitiveVector"></param>
		/// <returns>void</returns>
		inline void assign(const std::vector<GenericTypeOfSafeContextDerivative>& primitiveVector)
		{
			(this->composedData).assign(primitiveVector.begin(),primitiveVector.end());
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="other"></param>
		/// <returns>void</returns>
		inline void assign(const SafeVector<GenericTypeOfSafeContextDerivative>& other)
		{
			if (this != &other)
			{
				(this->composedData).assign((other.composedData).begin(),(other.composedData).end());
			}
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="index"></param>
		/// <param name="element"></param>
		/// <returns>void</returns>
		inline void insert(const std::size_t& index,const GenericTypeOfSafeContextDerivative& element)
		{
			if (index > (this->composedData).size())
			{
				SafeVector<GenericTypeOfSafeContextDerivative>::throwOutOfBoundException(index,(this->composedData).size());
			}
			else
			{
				(this->composedData).insert(this->composedData.begin() + index,element);
			}
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="index"></param>
		/// <param name="initializerList"></param>
		/// <returns>void</returns>
		inline void insert(const std::size_t& index,const std::initializer_list<GenericTypeOfSafeContextDerivative>& initializerList)
		{
			if (index > (this->composedData).size())
			{
				SafeVector<GenericTypeOfSafeContextDerivative>::throwOutOfBoundException(index,(this->composedData).size());
			}
			else
			{
				(this->composedData).insert(this->composedData.begin() + index,initializerList);
			}
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="index"></param>
		/// <param name="primitiveVector"></param>
		/// <returns>void</returns>
		inline void insert(const std::size_t& index,const std::vector<GenericTypeOfSafeContextDerivative>& primitiveVector)
		{
			if (index > (this->composedData).size())
			{
				SafeVector<GenericTypeOfSafeContextDerivative>::throwOutOfBoundException(index,(this->composedData).size());
			}
			else
			{
				(this->composedData).insert(this->composedData.begin() + index,primitiveVector.begin(),primitiveVector.end());
			}
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="index"></param>
		/// <param name="other"></param>
		/// <returns>void</returns>
		/// <exception cref="SafeContextException"/>
		inline void insert(const std::size_t& index,const SafeVector<GenericTypeOfSafeContextDerivative>& other)
		{
			if (index > (this->composedData).size())
			{
				SafeVector<GenericTypeOfSafeContextDerivative>::throwOutOfBoundException(index,(this->composedData).size());
			}
			else if (this == &other)
			{
				throw SafeContextException("Argument `other` has identically the same reference as the current instance of `SafeVector`!");
			}
			else
			{
				(this->composedData).insert(this->composedData.begin() + index,(other.composedData).begin(),(other.composedData).end());
			}
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="index"></param>
		/// <param name="inspector"></param>
		/// <returns>void</returns>
		/// <exception cref="SafeContextException"/>
		inline void inspectElement(const std::size_t& index,const ElementInspector& inspector) const
		{
			if (index >= (this->composedData).size())
			{
				SafeVector<GenericTypeOfSafeContextDerivative>::throwOutOfBoundException(index,(this->composedData).size());
			}
			else if (inspector == nullptr)
			{
				throw SafeContextException("Argument `inspector` is null!");
			}
			else
			{
				inspector((this->composedData)[index]);
			}
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="index"></param>
		/// <param name="mutator"></param>
		/// <returns>void</returns>
		/// <exception cref="SafeContextException"/>
		inline void mutateElement(const std::size_t& index,const ElementMutator& mutator)
		{
			if (index >= (this->composedData).size())
			{
				SafeVector<GenericTypeOfSafeContextDerivative>::throwOutOfBoundException(index,(this->composedData).size());
			}
			else if (mutator == nullptr)
			{
				throw SafeContextException("Argument `mutator` is null!");
			}
			else
			{
				mutator((this->composedData)[index]);
			}
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="index"></param>
		/// <returns>void</returns>
		inline void erase(const std::size_t& index)
		{
			if (index >= (this->composedData).size())
			{
				SafeVector<GenericTypeOfSafeContextDerivative>::throwOutOfBoundException(index,(this->composedData).size());
			}
			else
			{
				(this->composedData).erase((this->composedData).begin() + index);
			}
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="startingIndex"></param>
		/// <param name="endingIndex"></param>
		/// <returns>void</returns>
		/// <exception cref="SafeContextException"/>
		inline void erase(const std::size_t& startingIndex,const std::size_t& endingIndex)
		{
			if ((startingIndex > endingIndex) || (startingIndex > (this->composedData).size()) || (endingIndex > (this->composedData).size()))
			{
				throw SafeContextException("Argument `startingIndex`: `" + std::to_string(startingIndex) + "` and argument `endingIndex`: `" + std::to_string(endingIndex) + "` are out of bound, while the current vector size is `" + std::to_string((this->composedData).size()) + "`!");
			}
			else
			{
				(this->composedData).erase((this->composedData).begin() + startingIndex,(this->composedData).begin() + endingIndex);
			}
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="newCapacity"></param>
		/// <returns>void</returns>
		inline void reserve(const std::size_t& newCapacity)
		{
			(this->composedData).reserve(newCapacity);
		};

		/// <summary>
		///		dynamic
		///		inline
		///		noexcept
		/// </summary>
		/// <returns>void</returns>
		inline void clear() noexcept
		{
			(this->composedData).clear();
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <param name="newSize"></param>
		/// <returns>void</returns>
		inline void resize(const std::size_t& newSize)
		{
			(this->composedData).resize(newSize);
		};

		/// <summary>
		///		dynamic
		///		inline
		///		noexcept
		/// </summary>
		/// <param name="other"></param>
		/// <returns>void</returns>
		inline void swap(SafeVector<GenericTypeOfSafeContextDerivative>& other) noexcept
		{
			(this->composedData).swap(other.composedData);
		};

		/// <summary>
		///		dynamic
		///		inline
		/// </summary>
		/// <returns>void</returns>
		inline void shrinkToFit()
		{
			(this->composedData).shrink_to_fit();
		};
	};
};