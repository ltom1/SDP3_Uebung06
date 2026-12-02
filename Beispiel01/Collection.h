#ifndef COLLECTION_H
#define COLLECTION_H

#include "PlaylistElement.h"

#include <memory>
#include <vector>

/// @author Philip Ackermann
/// @date 02.12.2026
/// @brief A Collection
/// 
/// Stores playlist elements
class Collection : public PlaylistElement
{
public:
	/// @brief std::shared_ptr of this class
	using SPtr = std::shared_ptr<Collection>;

	/// @brief CTor
	/// @praram[in] name The name of the Collection
	Collection(std::string const& name);

	/// @brief Accepts a Visitor
	/// @param[in] visitor The Visitor to accept
	/// 
	/// Processes the operation of the corresponding Visitor to the Collection
	void Accept(IPlaylistVisitor& visitor) const override;


	/// @brief Adds a PlaylistElement to the Collection
	/// @param[in] elem The elemet to add
	void Add(PlaylistElement::SPtr elem);

private:
	/// @brief The elements in the Collection
	std::vector<PlaylistElement::SPtr> mElems;

};


#endif