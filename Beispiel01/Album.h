#ifndef ALBUM_H
#define ALBUM_H

#include "Song.h"

#include <vector>

/// @author Philip Ackermann
/// @date 02.12.2026
/// @brief An Album
/// 
/// Stores the associated artist and the Songs of the Album
class Album : public PlaylistElement
{
public:
	/// @brief std::weak_ptr of this class
	using WPtr = std::weak_ptr<Album>;
	
	/// @brief std::shared_ptr of this class
	using SPtr = std::shared_ptr<Album>;

	/// @brief CTor
	/// @praram[in] name The name of the Album
	/// @praram[in] artist The name of the Album
	Album(std::string const& name, std::string const& artist);

	/// @brief Accepts a Visitor
	/// @param[in] visitor The Visitor to accept
	/// 
	/// Processes the operation of the corresponding Visitor to the Album
	void Accept(IPlaylistVisitor& visitor) const override;

	/// @returns The artist of the Album
	std::string_view GetArtist() const;

	/// @returns The the number of Songs in the Album
	size_t GetSongCount() const;

	// gets Song access to Album::Add
	friend Song::SPtr Song::Construct(std::string const& name, size_t const duration, WPtr album);
private:
	
	/// @brief Adds a Song to the Album
	/// @param[in] song The Song to add
	void Add(Song::SPtr song);


	/// @brief The artist of the Album
	std::string mArtist;

	/// @brief The Songs of the Album
	std::vector<Song::SPtr> mSongs;



};

#endif