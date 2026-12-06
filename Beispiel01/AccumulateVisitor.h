#ifndef ACCUMULATEVISITOR_H
#define ACCUMULATEVISITOR_H

#include "IPlaylistVisitor.h"

class AccumulateVisitor : public IPlaylistVisitor, public Object
{
public:

	/// @brief Visits a Song
	/// @param[in] the Song to visit
	/// 
	/// Determines the lenght of a Song and stores it internally
	void Visit(Song const& song) override;
	
	/// @brief Visits an Album
	/// @param[in] the Album to visit
	/// 
	/// Determines the lenght of an Album and stores it internally
	void Visit(Album const& album) override;

	/// @brief Visits a Collection
	/// @param[in] the Collection to visit
	/// 
	/// Determines the lenght of a Collection and stores it internally
	void Visit(Collection const& collection) override;

	/// @brief Leaves an Album
	/// @param[in] the Album to leave
	/// 
	/// Performs specific operations after visiting an Album
	void Leave(Album const& album) override;

	/// @brief Leaves a Collection
	/// @param[in] the Collection to leave
	/// 
	/// Performs specific operations after visiting a Collection
	void Leave(Collection const& collection) override;


	/// @brief Gets the total duration of all visited Songs.
	/// @returns The total duration of all visited Songs.
	size_t GetDuration() const;

	/// @brief Gets the number of Songs that were visited.
	/// @returns The number of Songs that were visited.
	size_t GetSongCount() const;


private:

	/// @brief The duration of the visited element
	size_t mDuration = 0;

	/// @brief A counter for visited Songs
	size_t mSongCount = 0;
};

#endif
