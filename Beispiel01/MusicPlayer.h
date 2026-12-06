#ifndef MUSICPLAYER_H
#define MUSICPLAYER_H

#include "PlaylistElement.h"

#include <vector>
#include <ostream>


/// @author Thomas Lechner
/// @date 03.12.2026
/// @brief MusicPlayer that handles multiple PlaylistElement composites.
class MusicPlayer : public Object
{
public:
	/// @brief Add a new PlaylistElement to the top-level list.
	/// @param[in] elem A std::shared_ptr to the PlaylistElement to add.
	void Add(PlaylistElement::SPtr elem);

	/// @brief Remove a PlaylistElement from the top-level list.
	/// @param[in] elem A std::shared_ptr to the PlaylistElement to remove.
	/// 
	/// Throws an exception if the PlaylistElement is not found.
	void Remove(PlaylistElement::SPtr elem);


	/// @brief Plays all medias in the MusicPlayer and prints their output to the stream.
	/// @param[inout] ost The std::ostream to print the output to.
	void Play(std::ostream& ost) const;

	/// @brief Searches through all PlaylistElement objects and prints their name to the stream if the name contains the search pattern.
	/// @param[in] searchPattern The pattern to search for.
	/// @param[inout] ost The std::ostream to print the output to.
	void Search(std::string const& searchPattern, std::ostream& ost) const;

	/// @brief Calculates the total duration of ALL PlaylistElement objects in the top-level list.
	/// @returns The total duration in seconds.
	size_t GetDuration() const;

	/// @brief Calculates the total duration the provided PlaylistElement.
	/// @param[in] elem The PlaylistElement whose duration should be calculated.
	/// @returns The total duration in seconds.
	size_t GetDuration(PlaylistElement const& elem) const;

private:
	/// @brief The top-level PlaylistElement objects.
	std::vector<PlaylistElement::SPtr> mElems;
};

#endif