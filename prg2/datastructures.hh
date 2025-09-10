// Datastructures.hh

#ifndef DATASTRUCTURES_HH
#define DATASTRUCTURES_HH

#include "customtypes.hh"
#include <utility>
#include <vector>

// Add your own STL includes below this comment
#include <bits/stdc++.h>
#include <map>
#include <utility>

template <typename Type>
Type random_in_range(Type start, Type end);

// This is the class you are supposed to implement

class Datastructures
{
public:
  Datastructures();
  ~Datastructures();

  // Estimate of performance: O(1)
  // Short rationale for estimate: Return the size of bites vector directly,
  // which is a constant time operation.
  unsigned int get_bite_count();

  // Estimate of performance: O(n)
  // Short rationale for estimate: Linear in the size of the container (the number of elements).
  void clear_all();

  // Estimate of performance: O(n)
  // Short rationale for estimate: Return the vector having n elements, which cost O(n)
  std::vector<BiteID> all_bites();

  // Estimate of performance: O(n)
  // Short rationale for estimate: Search through the bites vector to find the bite by id, which is a linear search.
  // Best case: the bite was already existed in bites, return immediately at constant rate.
  // Worst case: the bite hasnt been in bites, add a new bite into bites.
  bool add_bite(BiteID /*id*/, const Name & /*name*/, Coord /*xy*/);

  // Estimate of performance: Worst case: O(n)/Best case: O(1)
  // Short rationale for estimate: Search through bites to find the bite by id.
  // Best case: if the bite is in the bites, thereby direct access to bite name using the bite ID.
  // Worst case: Search through the size of bites to find the bite's id, and the bite is not in bites.
  Name get_bite_name(BiteID /*id*/);

  // Estimate of performance: Worst case: O(n)/Best case: O(1)
  // Short rationale for estimate: Search through bites to find the bite by id.
  // Best case: if the bite is in the bites, thereby direct access to bite coord using the bite ID.
  // Worst case: Search through the size of bites to find the bite's id, and the bite is not in bites.
  Coord get_bite_coord(BiteID /*id*/);

  // We recommend you implement the operations below only after implementing the
  // ones above

  // Estimate of performance: O(n)
  // Short rationale for estimate: Return determined vector but in different situation.
  // Best case: the vector has already been sorted => just return the vector immediately.
  // Worst case: new bite(s) added so the vector has be to be created again regarding the set.
  std::vector<BiteID> get_bites_alphabetically();

  // Estimate of performance: O(n)
  // Short rationale for estimate: Return determined vector but in different situation.
  // Best case: the vector has already been sorted => just return the vector immediately.
  // Worst case: new bite(s) added or coord(s) changed so the vector has be to be created again regarding the set.
  std::vector<BiteID> get_bites_distance_increasing();

  // Estimate of performance: Best case: O(1)/Worst case: O(n)
  // Short rationale for estimate: Run through bites to find the sastified coord.
  // Best case: if the bite is in the bites, thereby direct access to bite name using the bite ID.
  // Worst case: Search through the size of bites to find the bite's coord, and the bite is not in bites.
  BiteID find_bite_with_coord(Coord /*xy*/);

  // Estimate of performance: O(n)
  // Short rationale for estimate: Run through countour to check whether it was already existed or it had no coords
  // Worst case: if the contour is new, thereby direct add contour with id, name, height, and coords
  // Best case: if the contour was already existed, return immediately at constant rate.
  bool add_contour(ContourID /*id*/, const Name & /*name*/, ContourHeight /*height*/,
                   std::vector<Coord> /*coords*/);

  // Estimate of performance: O(n)
  // Short rationale for estimate: Return the vector contains all the contours existed, which has n elements.
  std::vector<ContourID> all_contours();

  // Estimate of performance: O(n)
  // Short rationale for estimate: Search through contours to find the contour by id.
  // Best case: if the contour is in the contours, thereby direct access to contour's name using the bite ID.
  // Worst case: Search through the size of contours to find the contour's id, and the contour is not in contours.
  Name get_contour_name(ContourID /*id*/);

  // Estimate of performance: O(n)
  // Short rationale for estimate: Search through contours to find the contour by id.
  // Best case: if the contour is in the contours, thereby direct access to contour's coords using the bite ID.
  // Worst case: Search through the size of contours to find the contour's id, and the contour is not in contours.
  std::vector<Coord> get_contour_coords(ContourID /*id*/);

  // Estimate of performance: O(n)
  // Short rationale for estimate: Search through contours to find the contour by id.
  // Best case: if the contour is in the contours, thereby direct access to contour's height using the bite ID.
  // Worst case: Search through the size of contours to find the contour's id, and the contour is not in contours.
  ContourHeight get_contour_height(ContourID /*id*/);

  // Estimate of performance: O(n)
  // Short rationale for estimate: Search through contours to check whether
  // the contour was already existed or the parent of that was already existed or not.
  // Worst case: if the contour and parent contour are in the contours and meet all the conditions
  // thereby direct sign parentid to the parent of the contour.
  // Best case: contour or parent contour do not match conditions, return immediately at constant rate.
  bool add_subcontour_to_contour(ContourID /*id*/, ContourID /*parentid*/);

  // Estimate of performance: O(n)
  // Short rationale for estimate: Search through contours to check whether
  // the bite was already existed or the parent contour was already existed or not.
  // Worst case: if the bite and parent contour are in the contours and meet all the conditions
  // thereby direct sign bite to the parent of the contour.
  // Best case: bite or parent contour do not match conditions, return immediately at constant rate.
  bool add_bite_to_contour(BiteID /*biteid*/, ContourID /*parentid*/);

  // Estimate of performance: O(n)
  // Short rationale for estimate: Search through contours to find the bite by id.
  // Worst case: if the bite is not exist or have to traverse the contour hierarchy, where n is the height of the contour hierarchy.
  // Best case: if the bite is not in any contour, return immediately at constant rate.
  std::vector<ContourID> get_bite_in_contours(BiteID /*id*/);

  // Non-compulsory operations

  // Estimate of performance: O(n), where n is the number of subcontours of the given contour.
  // Short rationale for estimate: traverse through all subcontours once, and for each,
  // retrieve its children and add them to the result.
  std::vector<ContourID> all_subcontours_of_contour(ContourID /*id*/);

  // Estimate of performance: O(nlogn)
  // Short rationale for estimate: Sort function takes O(nlogn) according to cppreference.com
  std::vector<BiteID> get_bites_closest_to(Coord /*xy*/);

  // Estimate of performance: O(n^2)
  // Short rationale for estimate: searching the bite_id in vector takes O(n), erase it after that takes totally O(n^2)
  bool remove_bite(BiteID /*id*/);

  // Estimate of performance: O(n^2), where n are the heights of the contour hierarchies.
  // Short rationale for estimate: Collecting the ancestors of id1 takes O(n)
  // Traversing the ancestors of id2 and checking for common ancestors takes O(n^2) since
  // for each ancestor of id2, we perform a linear search in the ancestors of id1.
  ContourID get_closest_common_ancestor_of_contours(ContourID /*id1*/,
                                                    ContourID /*id2*/);




 /**
   * ============================
   * ============================
   * ========== PRG2 ============
   * ============================
   * ============================
   */

  // Estimate of performance: O(n)
  // Short rationale for estimate: Run through countour to check whether it was already existed or it had no coords
  // Worst case: if the contour is new, thereby direct add connection with bite_id1, bite_id2, connection_id, and coords
  // Best case: if the connection do not meet the conditions, return immediately at constant rate.
  bool add_connection(ConnectionID /*connectionid*/, BiteID /*id1*/, BiteID /*id2*/,
                      std::vector<Coord> /*xy*/);

  // Estimate of performance: O(n)
  // Short rationale for estimate: Clearing the connections involves erasing all entries from the map and list, where n is the size of those.
  void clear_connections();

  // Estimate of performance: O(n), where n is the number of neighboring bites.
  // Short rationale for estimate: Retrieves all bites connected to a given bite. This involves traversing all neighboring connections.
  std::vector<BiteID> get_next_bites_from(BiteID /*id*/);

  // Estimate of performance: O(n), where n is the total number of connections or the number of relevant connections between two bites.
  // Short rationale for estimate: If both id1 and id2 are provided, it looks for specific connections, which takes O(n), where n is the total number of connections.
  // If one or both are omitted, retrieving all relevant connections may take O(n).
  std::vector<ConnectionID> get_connections(BiteID id1 = NO_BITE, BiteID id2 = NO_BITE);

  // Estimate of performance: O(n), where n is the number of coordinates in the connection.
  // Short rationale for estimate: Retrieving the coordinates of a specific connection requires accessing the list of coordinates,
  // which depends on the number of intermediate points in the connection.
  std::vector<Coord> get_connection_coords(BiteID /*biteid*/,
                                           ConnectionID /*connectionid*/);

  // Estimate of performance: O(n^2)
  // Short rationale for estimate: This function performs a breadth-first search (BFS) to find any path between two bites.
  // BFS visits all nodes and edges once. However, between bites, there are n coords, resulting in O(n^2) complexity.
  std::vector<std::pair<Coord, Distance>> path_any(BiteID /*fromid*/, BiteID /*toid*/);

  // Non-compulsory operations

  // Estimate of performance: O(n^2log n)
  // Short rationale for estimate: This function uses Dijkstra’s algorithm with a priority queue to find the shortest path by distance.
  // Dijkstra’s algorithm has a complexity of O((n + m) log n) with a priority queue. However, between bites, there are n coords, resulting in (O(n^2)logn).
  std::vector<std::pair<Coord, Distance>> path_shortest(BiteID /*fromid*/,
                                                        BiteID /*toid*/);

  // Estimate of performance: O(n^2log n)
  // Short rationale for estimate: This function uses Dijkstra’s algorithm to minimize the number of bites visited.
  // The complexity is similar to shortest path search using a priority queue. However, between bites, there are n coords, resulting in (O(n^2)logn).
  std::vector<std::pair<Coord, Distance>> path_least_bites(BiteID /*fromid*/,
                                                           BiteID /*toid*/);

  // Estimate of performance: O(n^2log n)
  // Short rationale for estimate: This function uses Dijkstra’s algorithm, with additional tracking for minimizing uphill movements.
  // The complexity is O((n + m) log n) due to the priority queue used for Dijkstra’s algorithm. However, between bites, there are n coords, resulting in (O(n^2)logn).
  std::vector<std::pair<Coord, Distance>> path_least_uphill(BiteID /*fromid*/,
                                                            BiteID /*toid*/);



private:
  // Add stuff needed for your class implementation here
  struct Bite{
      BiteID id;
      Name name;
      Coord xy;
      ContourID contour_id = NO_CONTOUR;

  };
  std::unordered_map<BiteID, Bite> bites;
  std::vector<BiteID> bites_coords;
  std::vector<BiteID> bites_names;
  std::unordered_map<Coord, BiteID> bites_xy;
  std::unordered_map<BiteID, bool> bites_erase;
  bool sort_distance = false;
  bool sort_name = false;

  struct Contour{
      ContourID id;
      Name name;
      ContourHeight height;
      std::vector<Coord> coords;
      ContourID parent;
  };
  std::unordered_map<ContourID, Contour> contours;
  std::vector<ContourID> contours_coords;
  std::unordered_map<ContourID, std::vector<ContourID>> contours_subcontours;
  std::vector<ContourID> contours_name;

  struct Connection{
      ConnectionID connection_id;
      BiteID start;
      BiteID end;
      std::vector<Coord> coords;
  };
  std::unordered_map<ConnectionID, Connection> connections;
  std::unordered_map<BiteID, std::vector<ConnectionID>> bites_connections;
  std::unordered_map<BiteID, std::unordered_map<BiteID, std::vector<Coord>>> g;
  std::unordered_map<Coord, ContourHeight> coords_uphill;
  std::unordered_map<BiteID, ContourHeight> bites_uphill;
};

#endif // DATASTRUCTURES_HH
