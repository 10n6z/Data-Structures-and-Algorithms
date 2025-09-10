/**
 * @brief The Datastructures class
 * STUDENTS: Modify the code below to implement the functionality of the class.
 * Also remove comments from the parameter names when you implement an operation
 * (Commenting out parameter name prevents compiler from warning about unused
 * parameters on operations you haven't yet implemented.)
 */

#include "datastructures.hh"
#include "customtypes.hh"

Datastructures::Datastructures()
{
  // Write any initialization you need here
}

Datastructures::~Datastructures()
{
  // Write any cleanup you need here
}

unsigned int Datastructures::get_bite_count()
{
  // Replace the line below with your implementation
    return bites.size();
}

void Datastructures::clear_all()
{
  // Replace the line below with your implementation
    bites.clear();
    contours.clear();
    bites_coords.clear();
    bites_names.clear();
    bites_xy.clear();
    contours_coords.clear();
    contours_name.clear();
    contours_subcontours.clear();
    sort_distance_first = false;
    sort_name_first = false;
    bites_coords_sort.clear();
    bites_names_sort.clear();
}

std::vector<BiteID> Datastructures::all_bites()
{
  // Replace the line below with your implementation
    return bites_names;
}

bool Datastructures::add_bite(BiteID id, const Name & name, Coord xy)
{
    if(bites.find(id) != bites.end()) return false;
    if(bites_xy.find(xy) != bites_xy.end()) return false;
    bites[id] = {id, name, xy};
    bites_xy[xy] = id;

    sort_distance_first = false;
    sort_name_first = false;
    bites_names.push_back(id);
    bites_coords.push_back(id);
    bites_coords_sort.insert({id, xy.y, xy});
    bites_names_sort.insert({id, name});
    return true;
  // Replace the line below with your implementation
}

Name Datastructures::get_bite_name(BiteID id)
{
  // Replace the line below with your implementation
    if(bites.find(id) != bites.end()) return bites[id].name;
    return NO_NAME;
}

Coord Datastructures::get_bite_coord(BiteID id)
{
  // Replace the line below with your implementation
    if(bites.find(id) != bites.end()) return bites[id].xy;
    return NO_COORD;
}

std::vector<BiteID> Datastructures::get_bites_alphabetically()
{
  // Replace the line below with your implementation
    if(!sort_name_first){
        bites_names.clear();
        bites_names.reserve(bites_names_sort.size());
        for(const auto& x : bites_names_sort){
            bites_names.push_back(x.first);
        }
        sort_name_first = true;
    }
    return bites_names;
}

std::vector<BiteID> Datastructures::get_bites_distance_increasing()
{
  // Replace the line below with your implementation

    if(!sort_distance_first){
        bites_coords.clear();
        bites_coords.reserve(bites_coords_sort.size());
        for(const auto& x : bites_coords_sort){
            bites_coords.push_back(std::get<0>(x));
        }
        sort_distance_first = true;
    }
    return bites_coords;
}

BiteID Datastructures::find_bite_with_coord(Coord xy)
{
  // Replace the line below with your implementation
    if(bites_xy.find(xy) != bites_xy.end()) return bites_xy[xy];
    return NO_BITE;
}

bool Datastructures::change_bite_coord(BiteID id, Coord newcoord)
{
  // Replace the line below with your implementation
    if(bites.find(id) == bites.end()) return false;

    if(bites_xy.find(newcoord) != bites_xy.end()) return false;

    if (bites[id].contour_id != NO_CONTOUR) {
        const auto& contour = contours[bites[id].contour_id];
        if (std::find(contour.coords.begin(), contour.coords.end(), newcoord) == contour.coords.end()) {
            return false;
        }
    }
    bites_xy.erase(bites[id].xy);
    bites_xy[newcoord] = id;
    bites[id].xy = newcoord;
    bites_coords_sort.erase({id, bites[id].xy.y, bites[id].xy});
    bites_coords_sort.insert({id, newcoord.y, newcoord});
    sort_distance_first = false;
    return true;
}


bool Datastructures::add_contour(ContourID id, const Name & name, ContourHeight height,
                                 std::vector<Coord> coords)
{
  // Replace the line below with your implementation
    if(contours.find(id) != contours.end() or coords.empty() == true) return false;
    if(height > MAX_CONTOUR_HEIGHT or height < MAX_CONTOUR_HEIGHT-2*(MAX_CONTOUR_HEIGHT)) return false;

    contours[id] = {id, name, height, coords, NO_CONTOUR};
    contours_name.push_back(id);
    contours_subcontours[id] = {};
    return true;
}

std::vector<ContourID> Datastructures::all_contours()
{
  // Replace the line below with your implementation
    return contours_name;
}

Name Datastructures::get_contour_name(ContourID id)
{
  // Replace the line below with your implementation
    if(contours.find(id) != contours.end()) return contours[id].name;
    return NO_NAME;
}

std::vector<Coord> Datastructures::get_contour_coords(ContourID id)
{
  // Replace the line below with your implementation
    if(contours.find(id) != contours.end()) return contours[id].coords;
    return {NO_COORD};
}

ContourHeight Datastructures::get_contour_height(ContourID id)
{
  // Replace the line below with your implementation
    if(contours.find(id) != contours.end()) return contours[id].height;
    return NO_CONTOUR_HEIGHT;
}

bool Datastructures::add_subcontour_to_contour(ContourID id,
                                               ContourID parentid)
{
  // Replace the line below with your implementation
    if(contours.find(id) == contours.end() or contours.find(parentid) == contours.end()) return false;

    if(contours[id].parent != NO_CONTOUR) return false;

    if(abs(contours[id].height) < abs(contours[parentid].height)) return false;

    if(abs(contours[id].height - contours[parentid].height) != 1) return false;

    contours[id].parent = parentid;
    contours_subcontours[parentid].push_back(id);

    return true;
}

bool Datastructures::add_bite_to_contour(BiteID biteid, ContourID contourid)
{
  // Replace the line below with your implementation
    if(bites.find(biteid) == bites.end()) return false;

    if(contours.find(contourid) == contours.end()) return false;

    if(bites[biteid].contour_id != NO_CONTOUR) return false;

    if (std::find(contours[contourid].coords.begin(), contours[contourid].coords.end(),
                  bites[biteid].xy) == contours[contourid].coords.end()) {
        return false;
    }

    bites[biteid].contour_id = contourid;
    return true;
}

std::vector<ContourID> Datastructures::get_bite_in_contours(BiteID id)
{
  // Replace the line below with your implementation
    if (bites.find(id) == bites.end()) return {NO_CONTOUR};

    if (bites[id].contour_id == NO_CONTOUR) return {};
    std::vector<ContourID> result;
    ContourID current_contour = bites[id].contour_id;
    do {
        result.push_back(current_contour);
        current_contour = contours[current_contour].parent;
    } while (current_contour != NO_CONTOUR);
    return result;
}


std::vector<ContourID>
Datastructures::all_subcontours_of_contour(ContourID id)
{
  // Replace the line below with your implementation
    if (contours_subcontours.find(id) == contours_subcontours.end()) return {NO_CONTOUR};
    if (contours_subcontours.empty()) return {};

    std::vector<ContourID> all_subcontours;
    std::stack<ContourID> st;
    st.push(id);

    while (!st.empty()) {
        ContourID current_contour = st.top();
        st.pop();
        const auto& children = contours_subcontours[current_contour];
        for (const auto& subcontour : children) {
            all_subcontours.push_back(subcontour);
            st.push(subcontour);
        }
    }
    return all_subcontours;
}

ContourID
Datastructures::get_closest_common_ancestor_of_contours(ContourID id1,
                                                        ContourID id2)
{
  // Replace the line below with your implementation

    if (contours.find(id1) == contours.end() || contours.find(id2) == contours.end()) {
        return NO_CONTOUR;
    }
    std::vector<ContourID> ancestors1;
    ContourID current = id1;
    while (current != NO_CONTOUR) {
        ancestors1.push_back(current);
        current = contours[current].parent;
    }

    current = id2;
    while (current != NO_CONTOUR) {
        if (current != id1 and current != id2){
            if (std::find(ancestors1.begin(), ancestors1.end(), current) != ancestors1.end()) {
                return current;
            }
        }
        current = contours[current].parent;
    }

    return NO_CONTOUR;

}

bool Datastructures::remove_bite(BiteID id)
{
  // Replace the line below with your implementation
    if(bites.find(id) == bites.end()) return false;

    bites_coords.erase(std::find(bites_coords.begin(),bites_coords.end(),id));
    bites_names.erase(std::find(bites_names.begin(),bites_names.end(),id));
    bites_xy.erase(bites[id].xy);
    bites.erase(id);
    return true;
}

std::vector<BiteID> Datastructures::get_bites_closest_to(Coord xy)
{
  // Replace the line below with your implementation
    sort(bites_coords.begin(),bites_coords.end(),[this,xy](const BiteID& a, const BiteID& b){
       const Coord& xy1 = this->bites[a].xy;
       const Coord& xy2 = this->bites[b].xy;
       int dis1 = abs(xy.x-xy1.x) + abs(xy.y-xy1.y);
       int dis2 = abs(xy.x-xy2.x) + abs(xy.y-xy2.y);
       if(dis1 == dis2){
           if(xy1.y == xy2.y) return a < b;
           return xy1.y < xy2.y;
       }
       return dis1 < dis2;
    });
    sort_distance_first = false;
    std::vector<BiteID> closest_bites;
    for (size_t i = 0; i < bites_coords.size() && i < 3; ++i) closest_bites.push_back(bites_coords[i]);
    return closest_bites;
}
