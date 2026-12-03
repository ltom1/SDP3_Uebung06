#ifndef DURATIONVISITOR_H
#define DURATIONVISITOR_H

#include "IPlaylistVisitor.h"

class DurationVisitor : public IPlaylistVisitor, public Object
{
public:

	/// @brief Visits a Song
	/// @param[in] the Song to visit
	/// 
	/// Determines the lenght of a Song and stores it internally
	void Visit(Song::SPtr song) override;
	
	/// @brief Visits an Album
	/// @param[in] the Album to visit
	/// 
	/// Determines the lenght of an Album and stores it internally
	void Visit(Album::SPtr album) override;

	/// @brief Visits a Collection
	/// @param[in] the Collection to visit
	/// 
	/// Determines the lenght of a Collection and stores it internally
	void Visit(Collection::SPtr collection) override;


	/// @returns the duration of the visited element
	size_t GetDuration();


private:

	/// @brief The duration of the visited element
	size_t mDuration = 0;
};

#endif
