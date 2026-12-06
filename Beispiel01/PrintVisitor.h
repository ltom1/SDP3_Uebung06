#ifndef PRINTVISITOR_H
#define PRINTVISITOR_H

#include "IPlaylistVisitor.h"


/// @author Thomas Lechner
/// @date 04.12.2026
/// @brief Visitor that prints all data inside of the PlaylistElement composite.
/// 
/// Prints all PlaylistElement objects.
class PrintVisitor : public IPlaylistVisitor, public Object
{
public:
	/// @brief CTor.
	/// @param[in] ost The std::ostream to print the data to.
	PrintVisitor(std::ostream& ost);

	/// @brief Visits a Song.
	/// @param[in] song The Song to visit.
	/// 
	/// Outputs the Song's information on the ostream.
	void Visit(Song const& song) override;

	/// @brief Visits an Album.
	/// @param[in] album The Album to visit.
	/// 
	/// Outputs the Album's information on the ostream.
	void Visit(Album const& album) override;

	/// @brief Visits a Collection.
	/// @param[in] collection The Collection to visit.
	/// 
	/// Outputs the Collection's information on the ostream.
	void Visit(Collection const& collection) override;

	/// @brief Leaves an Album.
	/// @param[in] album The Album to leave.
	/// 
	/// Performs state changes after visiting an Album.
	void Leave(Album const& album) override;

	/// @brief Leaves a Collection.
	/// @param[in] collectioin The Collection to leave.
	/// 
	/// Performs state changes after visiting a Collection.
	void Leave(Collection const& collection) override;

private:

	/// @brief Formats a duration in seconds in the mm:ss format.
	/// @param[in] duration The duration in seconds.
	/// @returns The formatted mm:ss string.
	static std::string FormatDuration(size_t const duration);

	/// @brief The number of the last Song that was printed.
	size_t mSongNum = 0;

	/// @brief The indentation of the next media that gets printed.
	size_t mIndent = 0;

	/// @brief Constant for the indentation width (in spaces).
	static size_t constexpr INDENT_WIDTH = 2;

	/// @brief The std::ostream to print the data to.
	std::ostream& mStream;
};

#endif