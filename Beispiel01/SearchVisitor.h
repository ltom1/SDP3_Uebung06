#ifndef SEARCHVISITOR_H
#define SEARCHVISITOR_H

#include "IPlaylistVisitor.h"

#include <set>


/// @author Thomas Lechner
/// @date 04.12.2026
/// @brief Visitor that searches for PlaylistElement objects with a specific pattern in their name.
/// 
/// Found PlaylistElement objects are stored in an internal data structure and are printable after the visits.
class SearchVisitor : public IPlaylistVisitor, public Object
{
public:
	/// @brief CTor.
	/// @param[in] searchPattern The pattern to search for.
	SearchVisitor(std::string const& searchPattern);

	/// @brief Visits a Song.
	/// @param[in] song The Song to visit.
	/// 
	/// Checks if the Song's name matches the searchPattern.
	void Visit(Song const& song) override;

	/// @brief Visits an Album.
	/// @param[in] album The Album to visit.
	/// 
	/// Checks if the Album's name matches the searchPattern.
	void Visit(Album const& album) override;

	/// @brief Visits a Collection.
	/// @param[in] collection The Collection to visit.
	/// 
	/// Checks if the Collection's name matches the searchPattern.
	void Visit(Collection const& collection) override;

	/// @brief Leaves an Album.
	/// @param[in] album The Album to leave.
	/// 
	/// Unused for this visitor.
	void Leave(Album const& album) override;

	/// @brief Leaves a Collection.
	/// @param[in] collectioin The Collection to leave.
	/// 
	/// Unused for this visitor.
	void Leave(Collection const& collection) override;

	/// @brief Prints the search results.
	/// @param[inout] ost The std::ostream to print the results to.
	/// 
	/// Prints the names of all matching PlaylistElement objects.
	void Print(std::ostream& ost) const;

private:
	/// @brief The std::ostream to print the data to.
	std::string mSearchPattern;

	/// @brief Set of all matching PlaylistElement's names.
	///
	/// Each PlaylistElement can be in a Collection multiple times but we only want to print them once -> set.
	std::set<std::string_view> mFound;
};

#endif