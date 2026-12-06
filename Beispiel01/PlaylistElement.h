#ifndef PLAYLISTELEMENT_H
#define PLAYLISTELEMENT_H

#include "Object.h"

// Forward declarartion
// Header inclusion would cause a cyclic inclusion
class IPlaylistVisitor;

#include <string>
#include <memory>

/// @author Philip Ackermann
/// @date 02.12.2026
/// @brief An element in a playlist
/// 
/// Abstrct class for elements in a playlist of a MusicPlayer
/// Stores the Name of the element
class PlaylistElement : public Object
{
public:
	/// @brief std::shared_ptr of this class
	using SPtr = std::shared_ptr<PlaylistElement>;

	/// @returns The Name of the element
	std::string_view GetName() const;

	/// @brief Accepts a Visitor
	/// @param[in] visitor The Visitor to accept
	/// 
	/// Processes the operation of the corresponding Visitor to the element
	virtual void Accept(IPlaylistVisitor& visitor) const = 0;

	/// @brief Disallow copying.
	PlaylistElement(PlaylistElement const&) = delete;
	/// @brief Disallow assignment;
	PlaylistElement& operator=(PlaylistElement const&) = delete;

protected:
	
	/// @brief CTor
	/// @param[in] name The Name of the element
	PlaylistElement(std::string const& name);

private:

	/// @brief The Name of the element
	std::string const mName;
};


#endif