#ifndef SONG_H
#define SONG_H

#include "PlaylistElement.h"

// Forward declarartion
// Header inclusion would cause a cyclic inclusion
class Album;

#include <string>
#include <memory>

/// @author Philip Ackermann
/// @date 02.12.2026
/// @brief A Song
/// 
/// Stores length of Song and an album in which it is included
class Song : public PlaylistElement
{
public:
	/// @brief std::shared_ptr of this class
	using SPtr = std::shared_ptr<Song>;

	/// @brief CTor
	/// @param[in] name The Title of the Song
	/// @param[in] duration The duration of the Song
	/// 
	/// Consturctes a Songs that Belongs to no Album
	/// therefore it has also no interpret
	Song(std::string const& name, size_t const duration);

	/// @brief Accepts a Visitor
	/// @param[in] visitor The Visitor to accept
	/// 
	/// Processes the operation of the corresponding Visitor to the Song
	void Accept(IPlaylistVisitor& visitor) const override;

	/// @returns The title of the Song
	std::string_view GetSongName() const;

	/// @returns The name of the Album the Song belongs to
	std::string_view GetAlbumName() const;

	/// @returns The artist of the Song
	///
	/// Gets the information about the artist from the Album the Song belongs to
	std::string_view GetArtist() const;

	/// @returns The duration of the Song
	size_t GetDuration() const;

	/// @brief Constructes a Song that belongs to an Album
	/// @param[in] name The Title of the Song
	/// @param[in] duration The duration of the Song
	/// @param[in] album The album the Song belongs to
	/// 
	/// A Song Constructed with this method stores information about the Album 
	/// it belongs to. Also a reference to that Song will be added to the associated Album
	static SPtr Construct(std::string const& name, size_t const duration, std::weak_ptr<Album> album);


private:

	/// @brief The duration of the Song
	size_t const mDuration;

	/// @brief The Album the Song belongs to
	///
	/// Gets initilaized with nullptr (no Album)
	std::weak_ptr<Album> mAlbum;

};

#endif