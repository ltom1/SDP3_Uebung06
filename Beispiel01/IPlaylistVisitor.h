#ifndef IPLAYLISTVISITOR_H
#define IPLAYLISTVISITOR_H

#include "Album.h"
#include "Song.h"
#include "Collection.h"


/// @author Philip Ackermann
/// @date 02.12.2026
/// @brief A playlist visitor
/// 
/// Interface for Visitors that can visit playlist elements
class IPlaylistVisitor
{
public:
	/// @brief Visits a Song
	/// @param[in] the Song to visit
	/// 
	/// Performs specific operations on the Song
	virtual void Visit(Song const& song) = 0 ;

	/// @brief Visits an Album
	/// @param[in] the Album to visit
	/// 
	/// Performs specific operations on the Album
	virtual void Visit(Album const& album) = 0;
	
	/// @brief Visits a Collection
	/// @param[in] the Collection to visit
	/// 
	/// Performs specific operations on the Collection
	virtual void Visit(Collection const& collection) = 0;

	/// @brief Leaves an Album
	/// @param[in] the Album to leave
	/// 
	/// Performs specific operations after visiting an Album
	virtual void Leave(Album const& album) = 0;

	/// @brief Leaves a Collection
	/// @param[in] the Collection to leave
	/// 
	/// Performs specific operations after visiting a Collection
	virtual void Leave(Collection const& collection) = 0;

	/// @brief Default CTor.
	IPlaylistVisitor() = default;
	/// @brief Virtual DTor.
	virtual ~IPlaylistVisitor() = default;
	/// @brief Disallow copying.
	IPlaylistVisitor(IPlaylistVisitor const&) = delete;
	/// @brief Disallow assignment;
	IPlaylistVisitor& operator=(IPlaylistVisitor const&) = delete;
};

#endif