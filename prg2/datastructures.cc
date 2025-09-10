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
    bites_connections.clear();
    connections.clear();
    g.clear();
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
    bites_coords.push_back(id);
    bites_names.push_back(id);
    sort_distance = false;
    sort_name = false;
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
    if(sort_name == true) return bites_names;
    else{
        sort(bites_names.begin(),bites_names.end(), [this](const BiteID& a, const BiteID& b){
            return (this->bites[a].name == this->bites[b].name && a < b) ||
                    this->bites[a].name < this->bites[b].name;
        });
        sort_name = true;
        return bites_names;
    }
}

std::vector<BiteID> Datastructures::get_bites_distance_increasing()
{
  // Replace the line below with your implementation
    if(sort_distance == true) return bites_coords;
    else{
        sort(bites_coords.begin(),bites_coords.end(),[this](const BiteID& a, const BiteID& b){
           const Coord& xy1 = this->bites[a].xy;
           const Coord& xy2 = this->bites[b].xy;
           int dis1 = abs(xy1.x) + abs(xy1.y);
           int dis2 = abs(xy2.x) + abs(xy2.y);
           if(dis1 == dis2){
               if(xy1.y == xy2.y) return a < b;
               return xy1.y < xy2.y;
           }
           return dis1 < dis2;
        });
        sort_distance = true;
        return bites_coords;
    }
}

BiteID Datastructures::find_bite_with_coord(Coord xy)
{
  // Replace the line below with your implementation
    if(bites_xy.find(xy) != bites_xy.end()) return bites_xy[xy];
    return NO_BITE;
}

bool Datastructures::add_contour(ContourID id, const Name & name, ContourHeight height,
                                 std::vector<Coord> coords)
{
  // Replace the line below with your implementation
    if(contours.find(id) != contours.end() or coords.empty() == true) return false;
    if(height > MAX_CONTOUR_HEIGHT or height < MAX_CONTOUR_HEIGHT-2*(MAX_CONTOUR_HEIGHT)) return false;

    for(const Coord& xy : coords) coords_uphill[xy] = height;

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
    coords_uphill[bites[biteid].xy] = contours[contourid].height;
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
    sort_distance = false;
    std::vector<BiteID> closest_bites;
    for (size_t i = 0; i < bites_coords.size() && i < 3; ++i) closest_bites.push_back(bites_coords[i]);
    return closest_bites;
}

/**
 * ============================
 * ============================
 * ========== PRG2 ============
 * ============================
 * ============================
 */

bool Datastructures::add_connection(ConnectionID connectionid, BiteID id1, BiteID id2,
                                    std::vector<Coord> xy)
{
  // Replace the line below with your implementation
    if(bites.find(id1) == bites.end() || bites.find(id2) == bites.end()) return false;

    if(connections.find(connectionid) != connections.end()) return false;

    for (size_t i = 1; i < xy.size(); ++i) {
        if (!(xy[i-1].x == xy[i].x || xy[i-1].y == xy[i].y)) {
            return false;
        }
    }
    bites_connections[id1].push_back(connectionid);
    bites_connections[id2].push_back(connectionid);

    g[id1][id2] = xy;
    std::vector<Coord> coord(xy.rbegin(),xy.rend());
    g[id2][id1] = coord;

    xy.insert(xy.begin(),bites[id1].xy);
    xy.push_back(bites[id2].xy);
    connections[connectionid] = {connectionid, id1, id2, xy};

    return true;
}

void Datastructures::clear_connections()
{
  // Replace the line below with your implementation
    bites_connections.clear();
    connections.clear();
    g.clear();
}

std::vector<BiteID> Datastructures::get_next_bites_from(BiteID id)
{
  // Replace the line below with your implementation
    if(bites.find(id) == bites.end()) return {NO_BITE};
    if(bites_connections[id].empty()) return {};

    std::vector<ConnectionID> result;
    std::unordered_set<ConnectionID> s;
    for(const auto& con_id : bites_connections[id]){
        const auto& con = connections[con_id];
        if(con.start == id) s.insert(con.end);
        if(con.end == id) s.insert(con.start);
    }
    for(const auto& x : s) result.push_back(x);
    return result;
}

std::vector<ConnectionID> Datastructures::get_connections(BiteID id1, BiteID id2)
{
  (void)id1; //TODO: remove, a trick to get rid of the warning
  (void)id2; //TODO: remove, a trick to get rid of the warning
  // Replace the line below with your implementation
    if (id1 == NO_BITE and id2 == NO_BITE) {
        std::vector<ConnectionID> all_connections;
        std::unordered_set<ConnectionID> s;
        for (const auto& con : connections) {
            s.insert(con.first);
        }
        for (const auto& x : s) all_connections.push_back(x);
        return all_connections.empty() ? std::vector<ConnectionID>{} : all_connections;
    }

    if (id2 == NO_BITE) {
        if (bites.find(id1) == bites.end()) {
            return {NO_CONNECTION};
        }
        std::unordered_set<ConnectionID> s;
        std::vector<ConnectionID> bite_connections;
        for (const auto& id : bites_connections[id1]) {
            s.insert(id);
        }
        for(const auto& x : s) bite_connections.push_back(x);
        return bite_connections.empty() ? std::vector<ConnectionID>{} : bite_connections;
    }

    else{
        if(bites.find(id1) == bites.end() || bites.find(id2) == bites.end()) return {NO_CONNECTION};

        std::vector<ConnectionID> result;
        std::unordered_set<ConnectionID> s;
        for (const auto& id : bites_connections[id1]) {
            const auto& con = connections[id];
            if ((con.start == id2) || (con.end == id2)) {
                s.insert(id);
            }
        }
        for(const auto& x : s) result.push_back(x);
        return result.empty() ? std::vector<ConnectionID>{} : result;
    }
}

std::vector<Coord> Datastructures::get_connection_coords(BiteID biteid,
                                                         ConnectionID connectionid)
{
  // Replace the line below with your implementation
    if(bites.find(biteid) == bites.end() || connections.find(connectionid) == connections.end()) return {NO_COORD};

    const auto& connection = connections[connectionid];
    if(connection.start != biteid and connection.end != biteid) return {NO_COORD};

    if(connection.start == biteid) return connection.coords;
    else{
        std::vector<Coord> con = connection.coords;
        std::reverse(con.begin(),con.end());
        return con;
    }
}

std::vector<std::pair<Coord, Distance>> Datastructures::path_any(BiteID fromid, BiteID toid)
{
  // Replace the line below with your implementation
    if (bites.find(fromid) == bites.end() || bites.find(toid) == bites.end()) return { {NO_COORD, NO_DISTANCE} };

    if (fromid == toid) return {};

    std::unordered_map<BiteID, BiteID> parent;
    std::queue<BiteID> q;
    std::unordered_set<BiteID> visited;

    q.push(fromid);
    visited.insert(fromid);
    parent[fromid] = NO_BITE;

    while (!q.empty()) {
        BiteID current = q.front();
        q.pop();
        if (current == toid) {
            std::vector<BiteID> path;
            BiteID step = toid;
            while (step != NO_BITE) {
                path.push_back(step);
                step = parent[step];
            }
            std::reverse(path.begin(), path.end());

            std::vector<std::pair<Coord, Distance>> result;
            Distance total_distance = 0;
            Coord previous_coord = bites[path[0]].xy;
            result.push_back({previous_coord, total_distance});
            for (size_t i = 1; i < path.size(); ++i) {
                const Coord& current_coord = bites[path[i]].xy;
                auto connection_coords = g[path[i-1]][path[i]];

                for (const auto& intermediate_coord : connection_coords) {
                    Distance dist = abs(previous_coord.x - intermediate_coord.x) + abs(previous_coord.y - intermediate_coord.y);
                    total_distance += dist;
                    result.push_back({intermediate_coord, total_distance});
                    previous_coord = intermediate_coord;
                }
                Distance dist = abs(previous_coord.x - current_coord.x) + abs(previous_coord.y - current_coord.y);
                total_distance += dist;
                result.push_back({current_coord, total_distance});
                previous_coord = current_coord;
            }

            return result;
        }

        for (const auto& neighbor : g[current]) {
            if (visited.find(neighbor.first) == visited.end()) {
                visited.insert(neighbor.first);
                parent[neighbor.first] = current;
                q.push(neighbor.first);
            }
        }
    }
    return {};
}


// Non-compulsory operations
std::vector<std::pair<Coord, Distance>> Datastructures::path_shortest(BiteID fromid,
                                                                      BiteID toid)
{
  // Replace the line below with your implementation
    if (bites.find(fromid) == bites.end() || bites.find(toid) == bites.end()) return {{NO_COORD, NO_DISTANCE}};

    if (fromid == toid) return {};

    std::priority_queue<std::pair<Distance, BiteID>, std::vector<std::pair<Distance, BiteID>>, std::greater<>> pq;

    std::unordered_map<BiteID, Distance> dist;
    std::unordered_map<BiteID, BiteID> prev;

    for (const auto& bite : bites) {
        dist[bite.first] = INT_MAX;
        prev[bite.first] = NO_BITE;
    }
    dist[fromid] = 0;
    pq.push({0, fromid});

    while (!pq.empty()) {
        auto [current_dist, current_bite] = pq.top();
        pq.pop();

        if (current_bite == toid) break;

        for (const auto& [neighbor, coords] : g[current_bite]) {

            Distance path_distance = 0;
            Coord previous_coord = bites[current_bite].xy;
            for (const auto& coord : coords) {
                path_distance += abs(previous_coord.x - coord.x) + abs(previous_coord.y - coord.y);
                previous_coord = coord;
            }

            path_distance += abs(previous_coord.x - bites[neighbor].xy.x) + abs(previous_coord.y - bites[neighbor].xy.y);
            Distance new_dist = current_dist + path_distance;

            if (new_dist < dist[neighbor]) {
                dist[neighbor] = new_dist;
                prev[neighbor] = current_bite;
                pq.push({new_dist, neighbor});
            }
        }
    }

    if (dist[toid] == INT_MAX) return {};

    std::vector<BiteID> path;
    BiteID current = toid;
    while (current != NO_BITE) {
        path.push_back(current);
        current = prev[current];
    }
    std::reverse(path.begin(), path.end());

    std::vector<std::pair<Coord, Distance>> result;
    Distance total_distance = 0;
    Coord previous_coord = bites[path[0]].xy;
    result.push_back({previous_coord, total_distance});

    for (size_t i = 1; i < path.size(); ++i) {
        const Coord& current_coord = bites[path[i]].xy;
        auto connection_coords = g[path[i-1]][path[i]];
        for (const auto& intermediate_coord : connection_coords) {
            Distance dist = abs(previous_coord.x - intermediate_coord.x) + abs(previous_coord.y - intermediate_coord.y);
            total_distance += dist;
            result.push_back({intermediate_coord, total_distance});
            previous_coord = intermediate_coord;
        }
        Distance dist = abs(previous_coord.x - current_coord.x) + abs(previous_coord.y - current_coord.y);
        total_distance += dist;
        result.push_back({current_coord, total_distance});
        previous_coord = current_coord;
    }

    return result;

}
std::vector<std::pair<Coord, Distance>> Datastructures::path_least_bites(BiteID fromid,
                                                                         BiteID toid)
{
  // Replace the line below with your implementation
    if(bites.find(fromid) == bites.end() || bites.find(toid) == bites.end()) return {{NO_COORD, NO_DISTANCE}};

    if(fromid == toid) return {};

    std::priority_queue<std::pair<int, BiteID>, std::vector<std::pair<int, BiteID>>, std::greater<>> pq;
    std::unordered_map<BiteID, int> least_bites;
    least_bites[fromid] = 0;
    pq.push({0, fromid});
    std::unordered_map<BiteID, BiteID> prev;
    for (const auto& bite : bites) prev[bite.first] = NO_BITE;

    while(!pq.empty()){
        auto [bites_count, current_bite] = pq.top();
        pq.pop();
        if(current_bite == toid) break;
        for(const auto& [neighbor, coords] : g[current_bite]){
            int new_bites_count = bites_count + 1;
            if (least_bites.find(neighbor) == least_bites.end() || least_bites[neighbor] > new_bites_count) {
                least_bites[neighbor] = new_bites_count;
                prev[neighbor] = current_bite;
                pq.push({new_bites_count, neighbor});
            }
        }
    }

    if(prev[toid] == NO_BITE) return {};

    std::vector<BiteID> path;
    BiteID current = toid;
    while(current != NO_BITE){
        path.push_back(current);
        current = prev[current];
    }
    std::reverse(path.begin(), path.end());
    std::vector<std::pair<Coord, Distance>> result;
    Distance total_distance = 0;
    Coord previous_coord = bites[path[0]].xy;
    result.push_back({previous_coord, total_distance});
    for(size_t i = 1;i < path.size();i++){
        const Coord& current_coord = bites[path[i]].xy;
        auto connection_coords = g[path[i-1]][path[i]];
        for(const Coord& intermediate_coord : connection_coords){
            Distance dist = abs(intermediate_coord.x - previous_coord.x) + abs(intermediate_coord.y - previous_coord.y);
            total_distance += dist;
            result.push_back({intermediate_coord, total_distance});
            previous_coord = intermediate_coord;
        }
        Distance dist = abs(current_coord.x - previous_coord.x) + abs(current_coord.y - previous_coord.y);
        total_distance += dist;
        result.push_back({current_coord, total_distance});
        previous_coord = current_coord;
    }
    return result;
}
std::vector<std::pair<Coord, Distance>> Datastructures::path_least_uphill(BiteID fromid,
                                                                          BiteID toid)
{
  // Replace the line below with your implementation
    if (bites.find(fromid) == bites.end() || bites.find(toid) == bites.end()) return {{NO_COORD, NO_DISTANCE}};

    if (fromid == toid) return {};

    std::priority_queue<std::tuple<Distance, Distance, BiteID>, std::vector<std::tuple<Distance, Distance, BiteID>>, std::greater<>> pq;
    std::unordered_map<BiteID, std::pair<Distance, Distance>> uphill_dist;
    std::unordered_map<BiteID, BiteID> prev;

    for (const auto& bite : bites) {
        uphill_dist[bite.first] = {INT_MAX,INT_MAX};
        prev[bite.first] = NO_BITE;
    }

    uphill_dist[fromid] = {0,0};
    pq.push({0, 0, fromid});

    while (!pq.empty()) {
        auto [current_uphill, current_distance, current_bite] = pq.top();
        pq.pop();

        if (current_bite == toid) break;

        for (const auto& [neighbor, coords] : g[current_bite]) {
            Distance path_uphill = 0;
            Distance path_distance = 0;
            Coord previous_coord = bites[current_bite].xy;
            ContourHeight previous_height = coords_uphill[previous_coord];

            for (const auto& coord : coords) {
                path_distance += abs(previous_coord.x - coord.x) + abs(previous_coord.y - coord.y);
                previous_coord = coord;

                ContourHeight current_height = coords_uphill[coord];
                if (current_height > previous_height) path_uphill += current_height - previous_height;
                previous_height = current_height;
            }

            path_distance += abs(bites[neighbor].xy.x - previous_coord.x) + abs(bites[neighbor].xy.y - previous_coord.y);
            Distance new_dist = current_distance + path_distance;

            ContourHeight neighbor_height = coords_uphill[bites[neighbor].xy];
            if (neighbor_height > previous_height) path_uphill += neighbor_height - previous_height;
            Distance new_uphill = current_uphill + path_uphill;

            auto [old_uphill, old_distance] = uphill_dist[neighbor];
            if (new_uphill < old_uphill || (new_uphill == old_uphill && new_dist < old_distance)) {
                uphill_dist[neighbor] = {new_uphill, new_dist};
                prev[neighbor] = current_bite;
                pq.push({new_uphill, new_dist, neighbor});
            }
        }
    }

    if (prev[toid] == NO_BITE) return {};

    std::vector<BiteID> path;
    BiteID current = toid;
    while (current != NO_BITE) {
        path.push_back(current);
        current = prev[current];
    }
    std::reverse(path.begin(), path.end());

    std::vector<std::pair<Coord, Distance>> result;
    Distance total_distance = 0;
    Coord previous_coord = bites[path[0]].xy;
    result.push_back({previous_coord, total_distance});

    for (size_t i = 1; i < path.size(); ++i) {
        const Coord& current_coord = bites[path[i]].xy;
        auto connection_coords = g[path[i-1]][path[i]];

        for (const auto& intermediate_coord : connection_coords) {
            Distance dist = abs(previous_coord.x - intermediate_coord.x) + abs(previous_coord.y - intermediate_coord.y);
            total_distance += dist;
            result.push_back({intermediate_coord, total_distance});
            previous_coord = intermediate_coord;
        }

        Distance dist = abs(previous_coord.x - current_coord.x) + abs(previous_coord.y - current_coord.y);
        total_distance += dist;
        result.push_back({current_coord, total_distance});
        previous_coord = current_coord;
    }

    return result;
}
