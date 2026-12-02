#include "PlaylistElement.h"

PlaylistElement::PlaylistElement(std::string const& name) :
    mName{ name }
{}


std::string_view PlaylistElement::GetName() const
{
    return mName;
}


