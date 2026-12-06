#ifndef PLAYLISTFACTORY_H
#define PLAYLISTFACTORY_H

#include "Object.h"
#include "Album.h"
#include "Collection.h"


/// @author Thomas Lechner
/// @date 02.12.2026
/// @brief Factory class for PlaylistElement.
/// 
/// Constructs Song, Album and Collection.
class PlaylistFactory : public Object
{
public:
	/// @brief Create an std::shared_ptr to an Album.
	/// @param[in] name The name of the Album.
	/// @param[in] artist The artist of the Album.
	/// @returns A std::shared_ptr to the created Album.
	Album::SPtr CreateAlbum(std::string const& name, std::string const& artist) const;
	
	/// @brief Create an std::shared_ptr to a Collection.
	/// @param[in] name The name of the Collection.
	/// @returns A std::shared_ptr to the created Collection.
	Collection::SPtr CreateCollection(std::string const& name) const;
	
	/// @brief Create an std::shared_ptr to a Song and add the Song to its Album.
	/// @param[in] name The name of the Song.
	/// @param[in] duration The duration of the Song in seconds.
	/// @param[in] album The Album the Song belongs to and is added to.
	/// @returns A std::shared_ptr to the created Song.
	Song::SPtr CreateSong(std::string const& name, size_t const duration, Album::WPtr album) const;
};

#endif 