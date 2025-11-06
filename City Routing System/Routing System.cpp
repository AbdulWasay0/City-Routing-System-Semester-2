#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <sstream>
#include <queue>
#include <limits>
using namespace std;

// Node for representing routes between cities/locations
class RouteNode
{
public:
    int cityIndex;
    int distance;
    RouteNode* next;

    RouteNode(int cityIdx, int dist) : cityIndex(cityIdx), distance(dist), next(nullptr) {}
};

// Graph class using adjacency list
class Graph
{
private:
    RouteNode** adjacencyList;
    string* cities;
    int cityCount;

public:
    //Constructor
    Graph(int count) : cityCount(count)
    {
        adjacencyList = new RouteNode * [cityCount];
        for (int i = 0; i < cityCount; i++)
        {
            adjacencyList[i] = nullptr;
        }
        cities = new string[cityCount];
    }
    //Destructor
    ~Graph()
    {
        for (int i = 0; i < cityCount; i++)
        {
            RouteNode* current = adjacencyList[i];
            while (current != nullptr)
            {
                RouteNode* temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] adjacencyList;
        delete[] cities;
    }
    //For Addidng of new cities
    void addCity(int index, const string& name)
    {
        cities[index] = name;
    }
    //Adding different routes
    void addRoute(int from, int to, int distance)
    {
        RouteNode* newRoute = new RouteNode(to, distance);
        newRoute->next = adjacencyList[from];
        adjacencyList[from] = newRoute;

        newRoute = new RouteNode(from, distance);
        newRoute->next = adjacencyList[to];
        adjacencyList[to] = newRoute;
    }
    //Name of city is being returned
    string getCityName(int index)
    {
        return cities[index];
    }
    //Distance is being returned
    int getDistance(int from, int to)
    {
        RouteNode* current = adjacencyList[from];
        while (current != nullptr)
        {
            if (current->cityIndex == to)
                return current->distance;
            current = current->next;
        }
        return -1; // No route found
    }
    //Getting the total number of cities
    int getCityCount() const
    {
        return cityCount;
    }
    //Getting routes from cities
    RouteNode* getRoutesFromCity(int cityIndex)
    {
        return adjacencyList[cityIndex];
    }
    //Main Algorithm for Shortest Distance amony all cities.
    void Dijkstra_Algorithm(int start, int end, int* previous, int* distances)
    {
        const int INF = numeric_limits<int>::max();
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        for (int i = 0; i < cityCount; i++)
        {
            distances[i] = INF;
            previous[i] = -1;
        }
        distances[start] = 0;
        pq.push({ 0, start });

        while (!pq.empty())
        {
            //Retrieves the shortest distance of the city at the top of the queue.
            int currentDistance = pq.top().first;
            //Retrieves the city index associated with the shortest distance.
            int currentCity = pq.top().second;
            //Removes the processed city from the queue.
            pq.pop();

            if (currentDistance > distances[currentCity])
                continue; //Means better path has been found

            //Allows exploration of all neighbors connected to this city.
            RouteNode* current = adjacencyList[currentCity];
            while (current != nullptr)
            {
                int neighbor = current->cityIndex;
                int weight = current->distance;

                if (distances[currentCity] + weight < distances[neighbor])
                {
                    distances[neighbor] = distances[currentCity] + weight;
                    previous[neighbor] = currentCity;
                    pq.push({ distances[neighbor], neighbor });
                }
                current = current->next;
            }
        }
    }

    void reconstructPath(int start, int end, int* previous, string& path, int& totalDistance)
    {
        int current = end;
        totalDistance = 0;
        while (current != -1)
        {
            path = getCityName(current) + " -> " + path;
            int prev = previous[current];
            if (prev != -1)
            {
                totalDistance += getDistance(prev, current);
            }
            current = prev;
        }
        path = path.substr(0, path.length() - 4); // Remove last " -> "
    }
};

// Node for storing city shape and label
struct CityNode
{
    sf::Sprite cityShape;
    sf::Text cityLabel;
    CityNode* next;

    CityNode(const sf::Sprite& shape, const sf::Text& label)
        : cityShape(shape), cityLabel(label), next(nullptr) {}
};

void addCityNode(CityNode*& head, const sf::Sprite& shape, const sf::Text& label)
{
    CityNode* newNode = new CityNode(shape, label);
    if (!head)
    {
        head = newNode;
    }
    else
    {
        CityNode* temp = head;
        while (temp->next)
            temp = temp->next;
        temp->next = newNode;
    }
}

int getCityIndexByName(Graph& graph, const string& name)
{
    for (int i = 0; i < graph.getCityCount(); i++)
    {
        if (graph.getCityName(i) == name)
        {
            return i;
        }
    }
    return -1; // City not found
}

int main()
{
    const int cityCount = 5;
    Graph graph(cityCount);

    // Add cities
    graph.addCity(0, "Islamabad");
    graph.addCity(1, "Lahore");
    graph.addCity(2, "Pindi");
    graph.addCity(3, "Chakwal");
    graph.addCity(4, "Gujranwala");

    // Add routes (distances)
    graph.addRoute(0, 1, 380);
    graph.addRoute(0, 2, 24);
    graph.addRoute(0, 3, 109);
    graph.addRoute(0, 4, 218);
    //Islamabad Connected with every city
    graph.addRoute(1, 2, 300);
    graph.addRoute(1, 3, 289);
    graph.addRoute(1, 4, 83);
    //Lahore Connected with every city
    graph.addRoute(2, 3, 150);
    graph.addRoute(2, 4, 212);
    //Pindi si Connected with every other city
    graph.addRoute(3, 4, 110);
    //Gujranwala is connected with every other city

    sf::RenderWindow window(sf::VideoMode(800, 600), "Travel Planner");
    sf::Font font;
    if (!font.loadFromFile("Arial MT Black from Ever Fonts.ttf"))
    {
        cout << "Failed to load font!" << endl;
        return -1;
    }

    // The remaining part of the main function involves rendering and user input handling.
    // Ensure you have placeholder textures and a clear exit condition.
    // Load background texture
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("background.jpg"))
    {
        cout << "Failed to load background texture!" << endl;
        return -1;
    }
    sf::Sprite backgroundSprite(backgroundTexture);

    // Load city icon texture
    sf::Texture cityIconTexture;
    if (!cityIconTexture.loadFromFile("placeholder.png"))
    {
        cout << "Failed to load city icon!" << endl;
        return -1;
    }
    CityNode* cityHead = nullptr;
    // Define city positions
    sf::Vector2f positions[cityCount] =
    {
        {200, 100},
        {600, 100},
        {200, 400},
        {400, 300},
        {600, 400}
    };
    // Create city shapes and labels
    for (int i = 0; i < cityCount; i++)
    {
        sf::Sprite cityIcon(cityIconTexture);
        cityIcon.setPosition(positions[i].x - 10, positions[i].y - 10); // Center the icon

        sf::Text label;
        label.setFont(font);
        label.setString(graph.getCityName(i));
        label.setCharacterSize(18);
        label.setFillColor(sf::Color::Black);
        label.setPosition(positions[i].x - 10, positions[i].y - 30);

        addCityNode(cityHead, cityIcon, label);
    }

    string sourceCity = "";
    string destinationCity = "";
    string routeInfo = "Enter source city:";
    bool waitingForSource = true;
    string routeDistance = "";

    sf::Text inputText;
    inputText.setFont(font);
    inputText.setCharacterSize(20);
    inputText.setFillColor(sf::Color::Red);
    inputText.setPosition(10, 550);

    int previous[cityCount];
    int distances[cityCount];

    bool allowRetry = false;  // Flag to check if user can retry after invalid city input
    bool exitProgram = false;  // Flag to check if user wants to exit the program

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::TextEntered)
            {
                if (event.text.unicode == 8 && sourceCity.length() > 0) // Backspace
                {
                    if (waitingForSource)
                        sourceCity.pop_back();
                    else
                        destinationCity.pop_back();
                }
                else if (event.text.unicode == 13) // Enter key
                {
                    if (allowRetry)  // If retrying after invalid city input
                    {
                        if (routeInfo == "Invalid city names! Try again? (yes/no)")
                        {
                            if (sourceCity == "y" || sourceCity == "Y")  // Retry
                            {
                                sourceCity = "";       // Clear the input fields
                                destinationCity = "";
                                routeInfo = "Enter source city:";  // Reset the route info
                                routeDistance = "";  // Clear any previous route distance
                                waitingForSource = true;
                                allowRetry = false;  // Reset the retry flag
                            }
                            else if (sourceCity == "n" || sourceCity == "N")  // Exit
                            {
                                routeInfo = "Thank you for using the Travel Planner!";
                                routeDistance = "";

                                sf::Text thankYouText;
                                thankYouText.setFont(font);
                                thankYouText.setCharacterSize(20);
                                thankYouText.setFillColor(sf::Color::White);
                                thankYouText.setString(routeInfo);
                                thankYouText.setPosition(10, 450);

                                window.clear();
                                window.draw(thankYouText);
                                window.display();

                                sf::sleep(sf::seconds(3));
                                window.close();  // Close the window and exit
                            }
                        }
                    }
                    else if (waitingForSource)
                    {
                        waitingForSource = false;
                        routeInfo = "Enter destination city:";
                    }
                    else
                    {
                        int sourceIndex = getCityIndexByName(graph, sourceCity);
                        int destIndex = getCityIndexByName(graph, destinationCity);

                        if (sourceIndex != -1 && destIndex != -1)
                        {
                            graph.Dijkstra_Algorithm(sourceIndex, destIndex, previous, distances);
                            string path = "";
                            int totalDistance = 0;
                            graph.reconstructPath(sourceIndex, destIndex, previous, path, totalDistance);
                            routeInfo = "Suggested Path: " + path;
                            routeDistance = "Total Distance: " + to_string(totalDistance) + " km";
                        }
                        else
                        {
                            routeInfo = "Invalid city names!";
                            routeDistance = "";
                            allowRetry = true;  // Allow user to try again
                            sourceCity = "";  // Clear previous input for "yes/no"
                            routeInfo = "Invalid city names! Try again? (yes = 2/ no = 1)";
                        }
                    }
                }
                else if (event.text.unicode == '2') // Retry when "yes" is typed = 2
                {
                    sourceCity = "";       // Clear the input fields
                    destinationCity = "";
                    routeInfo = "Enter source city:";  // Reset the route info
                    routeDistance = "";  // Clear any previous route distance
                    waitingForSource = true;
                    allowRetry = false;  // Reset the retry flag
                }
                else if (event.text.unicode == '1') // Exit when "no" is typed = 1
                {
                    routeInfo = "Thank you for using the Travel Planner!";
                    routeDistance = "";

                    sf::Text thankYouText;
                    thankYouText.setFont(font);
                    thankYouText.setCharacterSize(20);
                    thankYouText.setFillColor(sf::Color::White);
                    thankYouText.setString(routeInfo);
                    thankYouText.setPosition(100, 450);

                    window.clear();
                    window.draw(thankYouText);
                    window.display();

                    sf::sleep(sf::seconds(2));
                    window.close();
                }
                else
                {
                    if (waitingForSource)
                        sourceCity += static_cast<char>(event.text.unicode);
                    else
                        destinationCity += static_cast<char>(event.text.unicode);
                }
            }
        }

        window.clear();
        window.draw(backgroundSprite); // Draw the background

        // Draw routes (lines between cities)
        for (int i = 0; i < cityCount; i++)
        {
            RouteNode* currentRoute = graph.getRoutesFromCity(i);
            while (currentRoute)
            {
                if (i < currentRoute->cityIndex) // Avoid duplicates
                {
                    // Check if the current route is part of the selected path
                    bool isPartOfPath = false;
                    if (routeInfo.find(graph.getCityName(i)) != string::npos &&
                        routeInfo.find(graph.getCityName(currentRoute->cityIndex)) != string::npos)
                    {
                        isPartOfPath = true;
                    }

                    if (isPartOfPath || (routeInfo == "No direct route! Suggested Path: " + graph.getCityName(i) + " -> " + graph.getCityName(currentRoute->cityIndex)))
                    {
                        sf::Vertex line[] =
                        {
                            sf::Vertex(positions[i], sf::Color::Red),
                            sf::Vertex(positions[currentRoute->cityIndex], sf::Color::Red)
                        };
                        window.draw(line, 2, sf::Lines);
                    }
                }
                currentRoute = currentRoute->next;
            }
        }
        // Draw the shortest path routes in blue
        int current = -1; // Initialize current to -1
        if (!routeInfo.empty() && routeInfo.find("Suggested Path:") != string::npos)
        {
            current = getCityIndexByName(graph, destinationCity);
            while (current != -1)
            {
                int prev = previous[current];
                if (prev != -1)
                {
                    // Draw the line for the shortest path
                    sf::Vertex line[] = {
                        sf::Vertex(positions[prev], sf::Color::Blue),
                        sf::Vertex(positions[current], sf::Color::Blue)
                    };
                    window.draw(line, 2, sf::Lines);
                }
                current = prev; // Move to the previous city
            }
        }
        // Draw cities using icons
        CityNode* currentCity = cityHead;
        while (currentCity)
        {
            window.draw(currentCity->cityShape);
            window.draw(currentCity->cityLabel);
            currentCity = currentCity->next;
        }

        // Display the current input and route information
        inputText.setString("Current Input: " + (waitingForSource ? sourceCity : destinationCity));
        window.draw(inputText);

        sf::Text routeInfoText;
        routeInfoText.setFont(font);
        routeInfoText.setCharacterSize(20);
        routeInfoText.setFillColor(sf::Color::Black);
        routeInfoText.setString(routeInfo + "\n" + routeDistance);
        routeInfoText.setPosition(10, 480);  // Position route info text

        window.draw(routeInfoText);

        window.display();
    }
    return 0;
}