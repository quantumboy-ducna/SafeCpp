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
#include <algorithm>
#include <atomic>
#include <cstdarg>
#include <deque>
#include <exception>
#include <iostream>
#include <mutex>
#include <string>
#include <typeinfo>
#include <vector>

/** Inclusion(s) of project's C++ header file(s).**/
#include "SafeContextBase.h"
#include "SafeContextException.h"
#include "SafeTrade.h"

/** Inclusion(s) of the standard C++ namespace(s).**/
using namespace std;


/** Main code.**/

#ifdef WINDOWS_VISUAL_CPP
#pragma warning(disable : 26110)
#endif

namespace Safe
{
	/// <summary>
	///		C++ class: `MemoryManager`.
	/// </summary>
	class SafeContextBase::MemoryManager final
	{
	private:
		static atomic<bool> Classification;
		static recursive_mutex ClassificationGuard;
		static mutex ShutdownGuard;


		deque<SafeContextBase*> trackedInstancePointerQueue;
		vector<SafeContextBase*> recycledInstancePointers;
		recursive_mutex memoryTrackerSynchronizationGuard;
		mutex memoryRecyclerSynchronizationGuard;

	public:
		/// <summary>
		///		C++ class: `ScopedClassification`.
		/// </summary>
		class ScopedClassification final
		{
		private:
			unique_lock<recursive_mutex> locker;
			bool previousState;

		public:
			/// <summary>
			///		Constructor of `ScopedClassification`.
			/// </summary>
			/// <param name="value"></param>
			explicit ScopedClassification(const bool& state);

			/// <summary>
			///		Copy constructor of `ScopedClassification`.
			/// </summary>
			ScopedClassification(const ScopedClassification&) = delete;

			/// <summary>
			///		Move constructor of `ScopedClassification`.
			/// </summary>
			ScopedClassification(ScopedClassification&&) = delete;

			/// <summary>
			///		Destructor of `ScopedClassification`.
			/// </summary>
			~ScopedClassification() noexcept;

			/// <summary>
			///		dynamic
			///		operator=
			/// </summary>
			/// <returns>ScopedClassification&amp;</returns>
			ScopedClassification& operator=(const ScopedClassification&) = delete;

			/// <summary>
			///		dynamic
			///		operator=
			/// </summary>
			/// <returns>ScopedClassification&amp;</returns>
			ScopedClassification& operator=(ScopedClassification&&) = delete;
		};

		static atomic<bool> Multithreading;
		static MemoryManager& StaticMemoryManagerReference;


		/// <summary>
		///		Constructor of `MemoryManager`.
		/// </summary>
		explicit MemoryManager() noexcept;

		/// <summary>
		///		Copy constructor of `MemoryManager`.
		/// </summary>
		inline MemoryManager(const MemoryManager&) = delete;

		/// <summary>
		///		Move constructor of `MemoryManager`.
		/// </summary>
		inline MemoryManager(MemoryManager&&) noexcept = delete;

		/// <summary>
		///		Destructor of `MemoryManager`.
		/// </summary>
		~MemoryManager() noexcept;

		/// <summary>
		///		static
		///		noexcept
		/// </summary>
		/// <returns>bool</returns>
		static bool getClassification() noexcept;

		/// <summary>
		///		static
		///		noexcept
		/// </summary>
		/// <param name="classification"></param>
		/// <returns>void</returns>
		static void setClassification(const bool& classification) noexcept;

		/// <summary>
		///		static
		/// </summary>
		/// <param name="chunkBufferElementPointers"></param>
		/// <param name="cardinality"></param>
		/// <param name="constructionInvoker"></param>
		/// <returns>void</returns>
		static void helpInitializeChunk(vector<SafeContextBase*>& chunkBufferElementPointers,const size_t& cardinality,const DefaultConstructionInvoker& constructionInvoker);

		/// <summary>
		///		static
		/// </summary>
		/// <param name="chunkBufferElementPointers"></param>
		/// <param name="sourceElementPointers"></param>
		/// <param name="cardinality"></param>
		/// <param name="constructionInvoker"></param>
		/// <returns>void</returns>
		static void helpDuplicateChunk(vector<SafeContextBase*>& chunkBufferElementPointers,const vector<const SafeContextBase*>& sourceElementPointers,const size_t& cardinality,const CopyConstructionInvoker& constructionInvoker);

		/// <summary>
		///		static
		/// </summary>
		/// <param name="chunkBufferElementPointers"></param>
		/// <param name="cardinality"></param>
		/// <returns>void</returns>
		static void helpDestroyChunk(const vector<SafeContextBase*>& chunkBufferElementPointers,const size_t& cardinality);

		/// <summary>
		///		static
		/// </summary>
		/// <param name="chunkBufferElementPointers"></param>
		/// <param name="cardinality"></param>
		/// <returns>void</returns>
		static void helpDisposeChunk(const vector<SafeContextBase*>& chunkBufferElementPointers,const size_t& cardinality);

		/// <summary>
		///		static
		/// </summary>
		/// <param name="instancePointer"></param>
		/// <param name="constructionInvoker"></param>
		/// <returns>void</returns>
		static void reconstructSafely(SafeContextBase* const instancePointer,const DefaultConstructionInvoker& constructionInvoker);

		/// <summary>
		///		static
		///		noexcept
		/// </summary>
		/// <returns>SafeContextBase::MemoryManager&amp;</returns>
		static SafeContextBase::MemoryManager& initializeStaticMemoryManager() noexcept;

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="instancePointer"></param>
		/// <returns>void</returns>
		void emplaceInstance(SafeContextBase* const instancePointer);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="instancePointer"></param>
		/// <returns>void</returns>
		/// <exception cref="SafeContextException"/>
		void displaceInstance(SafeContextBase* const instancePointer);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="instanceReference"></param>
		/// <returns>void</returns>
		void recycle(SafeContextBase& instanceReference);

		/// <summary>
		///		dynamic
		/// </summary>
		/// <param name="instancePointer"></param>
		/// <returns>void</returns>
		/// <exception cref="SafeContextException"/>
		void recycle(SafeContextBase* const instancePointer);

		/// <summary>
		///		dynamic
		///		noexcept
		/// </summary>
		/// <param name="typeInformation"></param>
		/// <returns>SafeContextBase*</returns>
		SafeContextBase* upcycle(const type_info& typeInformation) noexcept;

		/// <summary>
		///		dynamic
		/// </summary>
		/// <returns>void</returns>
		void shutdown();
	};


	SafeContextBase::MemoryManager::ScopedClassification::ScopedClassification(const bool& state) : locker(ClassificationGuard,std::defer_lock),previousState(false)
	{
		if (Multithreading.load() == true)
		{
			(this->locker).lock();
		}

		this->previousState = Classification.exchange(state);
	};
	SafeContextBase::MemoryManager::ScopedClassification::~ScopedClassification() noexcept
	{
		Classification.store(previousState);
	};

	SafeContextBase::MemoryManager::MemoryManager() noexcept : memoryTrackerSynchronizationGuard(),memoryRecyclerSynchronizationGuard()
	{
		this->trackedInstancePointerQueue = deque<SafeContextBase*>();
		this->recycledInstancePointers = vector<SafeContextBase*>();
	};
	SafeContextBase::MemoryManager::~MemoryManager() noexcept
	{
		this->shutdown();
	};

	SafeContextBase::SafeContextBase()
	{
		MemoryManager::StaticMemoryManagerReference.emplaceInstance(this);
	};
	SafeContextBase::SafeContextBase(const bool& classification)
	{
		MemoryManager::StaticMemoryManagerReference.emplaceInstance(this);
	};
	SafeContextBase::SafeContextBase(const SafeContextBase& other) noexcept(false)
	{
		MemoryManager::StaticMemoryManagerReference.emplaceInstance(this);
	};
	SafeContextBase::SafeContextBase(SafeContextBase&& other) noexcept(false)
	{
		MemoryManager::StaticMemoryManagerReference.emplaceInstance(this);
	};
	SafeContextBase::~SafeContextBase() noexcept
	{
		try
		{
			MemoryManager::StaticMemoryManagerReference.displaceInstance(this);
		}
		catch (const SafeContextException&)
		{
			cerr << "Access violation! The destructor of `SafeContextBase` is invoked manually on a polymorphic instance of type `SafeContextBase` which isn't managed or tracked." << endl;
			terminate();
		}
	};

	SafeContextHeapBase::SafeContextHeapBase() : SafeContextBase()
	{

	};
	SafeContextHeapBase::SafeContextHeapBase(const SafeContextHeapBase& other) noexcept(false) : SafeContextBase(static_cast<const SafeContextBase&>(other))
	{
	
	};
	SafeContextHeapBase::SafeContextHeapBase(SafeContextHeapBase&& other) noexcept(false) : SafeContextBase(static_cast<SafeContextBase&&>(other))
	{

	};
	SafeContextHeapBase::~SafeContextHeapBase() noexcept
	{
		if (SafeContextBase::MemoryManager::getClassification() == true)
		{
			cerr << "Access violation! The destructor of `SafeContextHeapBase` can't be invoked manually on a polymorphic instance of type `SafeContextHeapBase` (which also inherits `SafeContextBase`)! Memory stack allocation is not allowed for `SafeContextHeapBase`." << endl;
			terminate();
		}
	};


	atomic<bool> SafeContextBase::MemoryManager::Classification{true};
	recursive_mutex SafeContextBase::MemoryManager::ClassificationGuard = recursive_mutex();
	mutex SafeContextBase::MemoryManager::ShutdownGuard = mutex();
	atomic<bool> SafeContextBase::MemoryManager::Multithreading{false};
	SafeContextBase::MemoryManager& SafeContextBase::MemoryManager::StaticMemoryManagerReference = SafeContextBase::MemoryManager::initializeStaticMemoryManager();


	void SafeContextBase::MemoryManager::shutdown()
	{
		size_t i = 0;
		SafeContextBase::MemoryManager::ScopedClassification classifier(false);
		
		if (SafeContextBase::MemoryManager::Multithreading == true)
		{
			lock_guard<mutex> shutdownLock(ShutdownGuard);

			while (true)
			{
				SafeContextBase* currentInstancePointer = nullptr;

				if (currentInstancePointer == nullptr)
				{
					lock_guard<recursive_mutex> trackerLock(this->memoryTrackerSynchronizationGuard);

					if ((this->trackedInstancePointerQueue).empty() == true)
					{
						break;
					}
					else
					{
						currentInstancePointer = (this->trackedInstancePointerQueue).front();
					}
				}

				::delete currentInstancePointer;
			}
		}
		else
		{
			while (true)
			{
				SafeContextBase* currentInstancePointer = nullptr;

				if (currentInstancePointer == nullptr)
				{
					if ((this->trackedInstancePointerQueue).empty() == true)
					{
						break;
					}
					else
					{
						currentInstancePointer = (this->trackedInstancePointerQueue).front();
					}
				}

				::delete currentInstancePointer;
			}
		}
	};

	bool SafeContextBase::MemoryManager::getClassification() noexcept
	{
		if (SafeContextBase::MemoryManager::Multithreading == true)
		{
			lock_guard<recursive_mutex> classificationLock(ClassificationGuard);

			return Classification.load();
		}
		else
		{
			return Classification.load();
		}
	};

	void SafeContextBase::MemoryManager::setClassification(const bool& classification) noexcept
	{
		if (SafeContextBase::MemoryManager::Multithreading == true)
		{
			lock_guard<recursive_mutex> classificationLock(ClassificationGuard);

			MemoryManager::Classification.store(classification);
		}
		else
		{
			MemoryManager::Classification.store(classification);
		}
	};

	void SafeContextBase::MemoryManager::helpInitializeChunk(vector<SafeContextBase*>& chunkBufferElementPointers,const size_t& cardinality,const DefaultConstructionInvoker& constructionInvoker)
	{
		SafeContextBase::MemoryManager::ScopedClassification classifier(false);
		size_t i = 0;
		size_t constructionCardinality = 0;

		try
		{
			for (i = 0;i < cardinality;i++)
			{
				constructionInvoker(chunkBufferElementPointers[i]);
				constructionCardinality++;
			}
		}
		catch (...)
		{
			for (i = 0;i < constructionCardinality;i++)
			{
				(chunkBufferElementPointers[i])->~SafeContextBase();
			}

			throw;
		}
	};

	void SafeContextBase::MemoryManager::helpDuplicateChunk(vector<SafeContextBase*>& chunkBufferElementPointers,const vector<const SafeContextBase*>& sourceElementPointers,const size_t& cardinality,const CopyConstructionInvoker& constructionInvoker)
	{
		SafeContextBase::MemoryManager::ScopedClassification classifier(false);
		size_t i = 0;
		size_t constructionCardinality = 0;

		try
		{
			for (i = 0;i < cardinality;i++)
			{
				constructionInvoker(chunkBufferElementPointers[i],sourceElementPointers[i]);
				constructionCardinality++;
			}
		}
		catch (...)
		{
			for (i = 0;i < constructionCardinality;i++)
			{
				(chunkBufferElementPointers[i])->~SafeContextBase();
			}

			throw;
		}
	};

	void SafeContextBase::MemoryManager::helpDestroyChunk(const vector<SafeContextBase*>& chunkBufferElementPointers,const size_t& cardinality)
	{
		SafeContextBase::MemoryManager::ScopedClassification classifier(false);
		size_t i = 0;

		for (i = 0;i < cardinality;i++)
		{
			(chunkBufferElementPointers[i])->~SafeContextBase();
		}
	};

	void SafeContextBase::MemoryManager::helpDisposeChunk(const vector<SafeContextBase*>& chunkBufferElementPointers,const size_t& cardinality)
	{
		SafeContextBase::MemoryManager::ScopedClassification classifier(false);
		size_t i = 0;

		for (i = 0;i < cardinality;i++)
		{
			(chunkBufferElementPointers[i])->~SafeContextBase();
		}
	};

	void SafeContextBase::MemoryManager::reconstructSafely(SafeContextBase* const instancePointer,const DefaultConstructionInvoker& constructionInvoker)
	{
		SafeContextBase::MemoryManager::ScopedClassification classifier(false);
		instancePointer->~SafeContextBase();
		constructionInvoker(instancePointer);
		//cout << "Repurposed a polymorphic instance of type `SafeContextBase` at `" << reinterpret_cast<size_t>(instancePointer) << "`." << endl;
	};

	SafeContextBase::MemoryManager& SafeContextBase::MemoryManager::initializeStaticMemoryManager() noexcept
	{
		static MemoryManager instance = MemoryManager();

		return instance;
	};

	void SafeContextBase::MemoryManager::emplaceInstance(SafeContextBase* const instancePointer)
	{
		if (SafeContextBase::MemoryManager::Multithreading == true)
		{
			lock_guard<recursive_mutex> trackerLock(this->memoryTrackerSynchronizationGuard);
			(this->trackedInstancePointerQueue).push_back(instancePointer);
		}
		else
		{
			(this->trackedInstancePointerQueue).push_back(instancePointer);
		}

		//cout << "Emplaced a polymorphic instance of type `SafeContextBase` at `" << reinterpret_cast<size_t>(instancePointer) << "`." << endl;
	};

	void SafeContextBase::MemoryManager::displaceInstance(SafeContextBase* const instancePointer)
	{
		size_t i = 0;
		bool existence = false;

		if (SafeContextBase::MemoryManager::Multithreading == true)
		{
			lock_guard<recursive_mutex> trackerLock(this->memoryTrackerSynchronizationGuard);
			lock_guard<mutex> recyclerLock(this->memoryRecyclerSynchronizationGuard);
			size_t numberOfTrackedInstances = (this->trackedInstancePointerQueue).size();

			for (i = 0;i < numberOfTrackedInstances;i++)
			{
				if ((this->trackedInstancePointerQueue)[i] == instancePointer)
				{
					(this->trackedInstancePointerQueue).erase((this->trackedInstancePointerQueue).begin() + i);
					existence = true;
					break;
				}
			}

			i = 0;

			while (i < (this->recycledInstancePointers).size())
			{
				if ((this->recycledInstancePointers)[i] == instancePointer)
				{
					(this->recycledInstancePointers).erase((this->recycledInstancePointers).begin() + i);
				}
				else
				{
					i++;
				}
			}
		}
		else
		{
			size_t numberOfTrackedInstances = (this->trackedInstancePointerQueue).size();

			for (i = 0;i < numberOfTrackedInstances;i++)
			{
				if ((this->trackedInstancePointerQueue)[i] == instancePointer)
				{
					(this->trackedInstancePointerQueue).erase((this->trackedInstancePointerQueue).begin() + i);
					existence = true;
					break;
				}
			}

			i = 0;

			while (i < (this->recycledInstancePointers).size())
			{
				if ((this->recycledInstancePointers)[i] == instancePointer)
				{
					(this->recycledInstancePointers).erase((this->recycledInstancePointers).begin() + i);
				}
				else
				{
					i++;
				}
			}
		}

		if (existence == false)
		{
			throw SafeContextException("Can't displace instance provided by argument `instancePointer` because it is not managed or the double destruction is involved!");
		}

		//cout << "Displaced a polymorphic instance of type `SafeContextBase` at `" << reinterpret_cast<size_t>(instancePointer) << "`." << endl;
	};

	void SafeContextBase::MemoryManager::recycle(SafeContextBase& instanceReference)
	{
		this->recycle(&instanceReference);
	};

	void SafeContextBase::MemoryManager::recycle(SafeContextBase* const instancePointer)
	{
		bool existence = false;
		size_t i = 0;

		if (SafeContextBase::MemoryManager::Multithreading == true)
		{
			lock_guard<recursive_mutex> trackerLock(this->memoryTrackerSynchronizationGuard);
			lock_guard<mutex> recyclerLock(this->memoryRecyclerSynchronizationGuard);
			size_t numberOfTrackedInstances = (this->trackedInstancePointerQueue).size();

			for (i = 0;i < numberOfTrackedInstances;i++)
			{
				if (instancePointer == (this->trackedInstancePointerQueue)[i])
				{
					existence = true;

					if (find((this->recycledInstancePointers).begin(),(this->recycledInstancePointers).end(),instancePointer) == (this->recycledInstancePointers).end())
					{
						(this->recycledInstancePointers).push_back(instancePointer);
					}
					else
					{
						throw SafeContextException("The argument `instancePointer` is a pointer to an already recycled instance: `" + to_string(reinterpret_cast<uintptr_t>(instancePointer)) + "`!");
					}

					break;
				}
			}
		}
		else
		{
			size_t numberOfTrackedInstances = (this->trackedInstancePointerQueue).size();

			for (i = 0;i < numberOfTrackedInstances;i++)
			{
				if (instancePointer == (this->trackedInstancePointerQueue)[i])
				{
					existence = true;

					if (find((this->recycledInstancePointers).begin(),(this->recycledInstancePointers).end(),instancePointer) == (this->recycledInstancePointers).end())
					{
						(this->recycledInstancePointers).push_back(instancePointer);
					}
					else
					{
						throw SafeContextException("The argument `instancePointer` is a pointer to an already recycled instance: `" + to_string(reinterpret_cast<uintptr_t>(instancePointer)) + "`!");
					}

					break;
				}
			}
		}

		if (existence == false)
		{
			throw SafeContextException("The argument `instancePointer` is a pointer that doesn't hold a valid memory address of an managed instance: `" + to_string(reinterpret_cast<uintptr_t>(instancePointer)) + "`! It could be a memory address of an element of the memory chunk type `SafeMemoryChunk`.");
		}

		//cout << "Recycled a polymorphic instance of type `SafeContextBase` at `" << reinterpret_cast<size_t>(instancePointer) << "`." << endl;
	};

	SafeContextBase* SafeContextBase::MemoryManager::upcycle(const type_info& typeInformation) noexcept
	{
		size_t i = 0;
		SafeContextBase* result = nullptr;

		if (SafeContextBase::MemoryManager::Multithreading == true)
		{
			lock_guard<mutex> recyclerLock(this->memoryRecyclerSynchronizationGuard);
			size_t numberOfRecycledPointers = (this->recycledInstancePointers).size();

			for (i = 0;i < numberOfRecycledPointers;i++)
			{
				if (((this->recycledInstancePointers)[i])->getTypeInfo() == typeInformation)
				{
					result = (this->recycledInstancePointers)[i];
					(this->recycledInstancePointers).erase((this->recycledInstancePointers).begin() + i);
					break;
				}
			}
		}
		else
		{
			size_t numberOfRecycledPointers = (this->recycledInstancePointers).size();

			for (i = 0;i < numberOfRecycledPointers;i++)
			{
				if (((this->recycledInstancePointers)[i])->getTypeInfo() == typeInformation)
				{
					result = (this->recycledInstancePointers)[i];
					(this->recycledInstancePointers).erase((this->recycledInstancePointers).begin() + i);
					break;
				}
			}
		}

		//cout << "Upcycled a polymorphic instance of type `SafeContextBase` at `" << reinterpret_cast<size_t>(result) << "`." << endl;

		return result;
	};

	void* SafeContextBase::operator new(size_t memorySize)
	{
		return ::operator new(memorySize);
	};

	void* SafeContextBase::operator new[](size_t memoryArraySize)
	{
		return static_cast<SafeContextBase*>(::operator new[](memoryArraySize));
	};

	void SafeContextBase::operator delete(void* const memoryPointer) noexcept
	{
		::operator delete(memoryPointer);
	};

	void SafeContextBase::operator delete[](void* const memoryArrayPointer) noexcept
	{
		::operator delete[](memoryArrayPointer);
	};

	SafeContextBase* SafeContextBase::operator&() & noexcept
	{
		return this;
	};

	const SafeContextBase* SafeContextBase::operator&() const& noexcept
	{
		return this;
	};

	SafeContextBase* SafeContextBase::operator&() && noexcept
	{
		return this;
	};

	const SafeContextBase* SafeContextBase::operator&() const&& noexcept
	{
		return this;
	};

	SafeContextBase& SafeContextBase::operator=(const SafeContextBase& other) noexcept
	{
		return *this;
	};

	SafeContextBase& SafeContextBase::operator=(SafeContextBase&& other) noexcept
	{
		return *this;
	};

	bool SafeContextBase::operator==(const SafeContextBase& other) const noexcept
	{
		return (this == &other);
	};

	SafeContextBase& SafeContextBase::constructInstanceOnMemoryHeap()
	{
		return *(::new SafeContextBase());
	};

	void SafeContextBase::destructInstanceOnMemoryHeap(SafeContextBase* const instancePointer) noexcept
	{
		SafeContextBase::MemoryManager::ScopedClassification classifier(false);
		MemoryManager::StaticMemoryManagerReference.displaceInstance(instancePointer);
		::delete instancePointer;
	};

	void SafeContextBase::reconstructSafely(SafeContextBase* const instancePointer,const DefaultConstructionInvoker& constructionInvoker)
	{
		MemoryManager::reconstructSafely(instancePointer,constructionInvoker);
	};

	void SafeContextBase::helpInitializeChunk(vector<SafeContextBase*>& chunkBufferElementPointers,const size_t& cardinality,const DefaultConstructionInvoker& constructionInvoker)
	{
		MemoryManager::helpInitializeChunk(chunkBufferElementPointers,cardinality,constructionInvoker);
	};

	void SafeContextBase::helpDuplicateChunk(std::vector<SafeContextBase*>& chunkBufferElementPointers,const std::vector<const SafeContextBase*>& sourceElementPointers,const std::size_t& cardinality,const CopyConstructionInvoker& constructionInvoker)
	{
		MemoryManager::helpDuplicateChunk(chunkBufferElementPointers,sourceElementPointers,cardinality,constructionInvoker);
	};

	void SafeContextBase::destroyDerivedChunkOnMemoryHeap(const std::vector<SafeContextBase*>& chunkBufferElementPointers,const std::size_t& cardinality)
	{
		MemoryManager::helpDestroyChunk(chunkBufferElementPointers,cardinality);
	};

	void SafeContextBase::helpDisposeChunk(const vector<SafeContextBase*>& chunkBufferElementPointers,const size_t& cardinality)
	{
		MemoryManager::helpDisposeChunk(chunkBufferElementPointers,cardinality);
	};

	SafeContextBase* SafeContextBase::upcycle(const type_info& typeInformation) noexcept
	{
		return MemoryManager::StaticMemoryManagerReference.upcycle(typeInformation);
	};

	void SafeContextBase::finalize(SafeContextBase*& pointer) noexcept
	{
		pointer = nullptr;
	};

	void SafeContextBase::enableMultithreadedMode() noexcept
	{
		SafeContextBase::MemoryManager::Multithreading = true;
	};

	bool SafeContextBase::checkReferenceEquality(const SafeContextBase& first,const SafeContextBase& second) noexcept
	{
		return (&first == &second);
	};

	void SafeContextBase::recycle(SafeContextBase& instanceReference)
	{
		MemoryManager::StaticMemoryManagerReference.recycle(instanceReference);
	};

	void SafeContextBase::recycle(SafeContextBase* const instancePointer)
	{
		MemoryManager::StaticMemoryManagerReference.recycle(instancePointer);
	};

	size_t SafeContextBase::getMemorySize() const noexcept
	{
		return sizeof(*this);
	};

	const type_info& SafeContextBase::getTypeInfo() const noexcept
	{
		return typeid(*this);
	};

	size_t SafeContextBase::getHashCode() const noexcept
	{
		return typeid(*this).hash_code();
	};

	bool SafeContextBase::checkSafety() const noexcept
	{
		return true;
	};

	void* SafeContextHeapBase::operator new(std::size_t memorySize)
	{
		return ::operator new(memorySize);
	};

	void SafeContextHeapBase::operator delete(void* const memoryPointer) noexcept
	{
		::operator delete(memoryPointer);
	};

	void* SafeContextHeapBase::operator new[](std::size_t memoryArraySize)
	{
		return static_cast<SafeContextHeapBase*>(::operator new[](memoryArraySize));
	};

	void SafeContextHeapBase::operator delete[](void* const memoryArrayPointer) noexcept
	{
		::operator delete[](memoryArrayPointer);
	};

	SafeContextHeapBase& SafeContextHeapBase::operator=(const SafeContextHeapBase& other) noexcept
	{
		SafeContextBase::operator=(static_cast<const SafeContextBase&>(other));

		return *this;
	};

	SafeContextHeapBase& SafeContextHeapBase::operator=(SafeContextHeapBase&& other) noexcept
	{
		SafeContextBase::operator=(static_cast<SafeContextBase&&>(other));

		return *this;
	};

	bool SafeContextHeapBase::operator==(const SafeContextHeapBase& other) const noexcept
	{
		return (SafeContextBase::checkReferenceEquality(*this,other) == true);
	};

	bool SafeContextHeapBase::checkSafetyOnMemoryHeap() const noexcept
	{
		return true;
	};
};