// ImGui SDL2/OpenGL3
#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_opengl3.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <SDL2/SDL_image.h>
#include <vector>
#include <string>
#include <functional>
#include <map>
#include "TramCar.h"
#include "LockerHash.h"
#include "JurassicHeap.h"
#include "ScoreAVL.h"
#include "ParkGraph.h"
#include "RideQueue.h"
#include "TrackStack.h"

int main(int, char **)
{
    // Setup SDL
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_GAMECONTROLLER) != 0)
    {
        printf("Error: %s\n", SDL_GetError());
        return -1;
    }
    // GL 3.0 + GLSL 130
    const char *glsl_version = "#version 130";
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
    // SDL_Window *window = SDL_CreateWindow("Mini Universal Manager", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 800, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    SDL_Window *window = SDL_CreateWindow("Mini Universal Manager", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 800, SDL_WINDOW_OPENGL | SDL_WINDOW_FULLSCREEN_DESKTOP);
    SDL_GLContext gl_context = SDL_GL_CreateContext(window);
    SDL_GL_SetSwapInterval(1); // Enable vsync

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    ImGui::StyleColorsDark();

    // Setup Platform/Renderer backends
    ImGui_ImplSDL2_InitForOpenGL(window, gl_context);
    ImGui_ImplOpenGL3_Init(glsl_version);

    // Load image for background
    SDL_Surface *imageSurface = IMG_Load("assets/universal_theme.jpg");
    if (!imageSurface)
    {
        printf("Failed to load image: %s\n", IMG_GetError());
        // handle error (e.g., exit or continue without image)
    }
    // Convert SDL_Surface to OpenGL texture
    GLuint imageTexture = 0;
    int imageWidth = 0, imageHeight = 0;
    if (imageSurface)
    {
        glGenTextures(1, &imageTexture);
        glBindTexture(GL_TEXTURE_2D, imageTexture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        GLenum format = GL_RGB;
        if (imageSurface->format->BytesPerPixel == 4)
            format = GL_RGBA;
        glTexImage2D(GL_TEXTURE_2D, 0, format, imageSurface->w, imageSurface->h, 0, format, GL_UNSIGNED_BYTE, imageSurface->pixels);
        glBindTexture(GL_TEXTURE_2D, 0);
        imageWidth = imageSurface->w;
        imageHeight = imageSurface->h;
    }

    // Create instances of all data structures
    static StudioTourTram *myTram = new StudioTourTram();
    static LockerHashTable *myLockers = new LockerHashTable();
    static JurassicHeap *mySecurity = new JurassicHeap();
    static ParkGraph *myMap = new ParkGraph();
    static ScoreAVL *myScores = new ScoreAVL();
    static RideQueue *myQueue = new RideQueue();
    static TrackStack *myBuilder = new TrackStack();

    // Helper to initialize map data only once
    static bool mapInitialized = false;
    // Store screen positions for the nodes (Visuals only)
    static std::map<std::string, ImVec2> nodePositions;

    if (!mapInitialized)
    {
        // 1. Setup Logic Connections
        myMap->addPath("Entrance", "Hogwarts");
        myMap->addPath("Entrance", "Jurassic World");
        myMap->addPath("Hogwarts", "Simpsons");
        myMap->addPath("Jurassic World", "Nintendo");
        myMap->addPath("Simpsons", "Nintendo"); // Circular path to make it interesting

        // 2. Setup Visual Coordinates (Relative to window)
        nodePositions["Entrance"] = ImVec2(100, 300);
        nodePositions["Hogwarts"] = ImVec2(300, 100);
        nodePositions["Jurassic World"] = ImVec2(300, 500);
        nodePositions["Simpsons"] = ImVec2(500, 100);
        nodePositions["Nintendo"] = ImVec2(600, 350);

        mapInitialized = true;
    }

    // Main loop
    bool done = false;
    while (!done)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT)
                done = true;
            if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE && event.window.windowID == SDL_GetWindowID(window))
                done = true;
        }

        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Mini Universal Manager");
        // Show image if loaded
        if (imageTexture)
        {
            ImGui::Text("Universal Theme:");
            ImGui::Image((void *)(intptr_t)imageTexture, ImVec2((float)imageWidth, (float)imageHeight));
        }
        if (ImGui::Button("Exit"))
            done = true;

        // 1. TRAM SECTION
        if (ImGui::CollapsingHeader("Studio Tour (Linked List)"))
        {
            static int newCarID = 100;
            ImGui::InputInt("Car ID", &newCarID);

            if (ImGui::Button("Add Car"))
            {
                myTram->addCar(newCarID, "Standard Car");
                newCarID++;
            }
            ImGui::SameLine();
            if (ImGui::Button("Remove Last"))
            {
                myTram->removeLastCar();
            }

            auto tramVisuals = myTram->getTramVisualization();
            for (const auto &carStr : tramVisuals)
            {
                ImGui::Text(carStr.c_str());
                ImGui::SameLine();
                ImGui::ArrowButton("##link", ImGuiDir_Right);
                ImGui::SameLine();
            }
            ImGui::NewLine();
        }

        // 2. JURASSIC WORLD SECTION
        if (ImGui::CollapsingHeader("Jurassic World (Heap)"))
        {
            // 1. CONTROL PANEL
            static char alertName[128] = "Raptor Loose"; // Default text
            static int dangerLevel = 50;

            ImGui::Text("Security Terminal:");
            ImGui::InputText("Threat Desc", alertName, IM_ARRAYSIZE(alertName));
            ImGui::SliderInt("Danger Level", &dangerLevel, 1, 100);

            if (ImGui::Button("REPORT THREAT (Push)"))
            {
                mySecurity->reportEmergency(std::string(alertName), dangerLevel);
            }

            ImGui::SameLine();

            // Only allow resolving if there is something to resolve
            if (mySecurity->heap.empty())
                ImGui::BeginDisabled();
            if (ImGui::Button("DEPLOY ASSETS (Pop Max)"))
            {
                mySecurity->resolveEmergency();
            }
            if (mySecurity->heap.empty())
                ImGui::EndDisabled();

            ImGui::Separator();

            // 2. VISUALIZATION
            // We split this into "ACTIVE THREAT" (Root) and "QUEUE" (The rest)

            if (mySecurity->heap.empty())
            {
                ImGui::TextColored(ImVec4(0, 1, 0, 1), "SYSTEM ALL CLEAR. NO THREATS.");
            }
            else
            {
                // --- DRAW THE ROOT (Index 0) ---
                Alert &root = mySecurity->heap[0];

                ImGui::Text("!!! CURRENT ACTIVE EMERGENCY !!!");

                // Make the button BIG and RED
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.1f, 0.1f, 1.0f)); // Red
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.0f, 0.2f, 0.2f, 1.0f));
                ImGui::Button((root.description + " (Lvl: " + std::to_string(root.dangerLevel) + ")").c_str(), ImVec2(ImGui::GetWindowContentRegionMax().x, 50));
                ImGui::PopStyleColor(2);

                // --- DRAW THE REST OF THE HEAP (The internal array) ---
                ImGui::NewLine();
                ImGui::Text("Containment Queue (Internal Array View):");

                for (int i = 0; i < mySecurity->heap.size(); i++)
                {
                    Alert &a = mySecurity->heap[i];

                    // Calculate a color based on danger (Green -> Red)
                    float redness = a.dangerLevel / 100.0f;
                    ImVec4 color = ImVec4(redness, 1.0f - redness, 0.0f, 1.0f);

                    ImGui::Text("Idx %d: ", i);
                    ImGui::SameLine();

                    // Draw a progress bar for the visual flair
                    char label[64];
                    sprintf(label, "%s (%d)", a.description.c_str(), a.dangerLevel);
                    ImGui::ProgressBar(a.dangerLevel / 100.0f, ImVec2(0.0f, 0.0f), label);
                }
            }
        }

        // 3. LOCKER HASH TABLE SECTION
        if (ImGui::CollapsingHeader("Guest Lockers (Hash Table)"))
        {

            // 1. INPUT CONTROLS
            static char nameBuf[128] = "";
            static char itemBuf[128] = "";

            ImGui::Text("Check-In Station:");
            ImGui::InputText("Guest Name", nameBuf, IM_ARRAYSIZE(nameBuf));
            ImGui::InputText("Item to Store", itemBuf, IM_ARRAYSIZE(itemBuf));

            if (ImGui::Button("Check In Bag"))
            {
                myLockers->checkIn(std::string(nameBuf), std::string(itemBuf));
                // Clear inputs for convenience
                memset(nameBuf, 0, sizeof(nameBuf));
                memset(itemBuf, 0, sizeof(itemBuf));
            }

            ImGui::SameLine();

            if (ImGui::Button("Check Out Bag"))
            {
                myLockers->checkOut(std::string(nameBuf));
            }

            ImGui::Separator();

            // 2. VISUALIZATION (The Locker Banks)
            ImGui::Text("Locker Banks (Rows):");

            // Loop through all 10 buckets
            for (int i = 0; i < 10; i++)
            {
                // Draw the Bucket Label (e.g., "Bank 0")
                ImGui::Text("Bank %d:", i);
                ImGui::SameLine();

                // Check if empty
                if (myLockers->table[i].empty())
                {
                    ImGui::TextDisabled("[ Empty ]");
                }
                else
                {
                    // Draw the CHAIN (Collision List)
                    for (const auto &item : myLockers->table[i])
                    {
                        // Draw a colored box for each item
                        ImGui::PushStyleColor(ImGuiCol_Button, (ImVec4)ImColor::HSV(0.6f, 0.6f, 0.6f));
                        ImGui::Button((item.guestName + ": " + item.item).c_str());
                        ImGui::PopStyleColor();

                        // Draw arrow if there is another item after this one (Chaining)
                        ImGui::SameLine();
                        ImGui::Text("->");
                        ImGui::SameLine();
                    }
                    ImGui::Text("END");
                }
            }
        }

        // 4. PARK MAP SECTION
        if (ImGui::CollapsingHeader("Park Map (Graph & BFS)"))
        {

            // 1. CONTROLS
            static char startNode[128] = "Entrance";
            static char endNode[128] = "Nintendo";
            static std::vector<std::string> currentPath;

            ImGui::Text("Navigation System:");
            ImGui::InputText("Start Location", startNode, IM_ARRAYSIZE(startNode));
            ImGui::InputText("Target Location", endNode, IM_ARRAYSIZE(endNode));

            if (ImGui::Button("Find Shortest Path (BFS)"))
            {
                currentPath = myMap->getShortestPath(std::string(startNode), std::string(endNode));
            }

            ImGui::Separator();

            // 2. DRAWING THE MAP
            // Get the draw list (This allows us to draw raw lines/circles)
            ImDrawList *draw_list = ImGui::GetWindowDrawList();
            ImVec2 p = ImGui::GetCursorScreenPos(); // Current window position

            // Offset all coordinates by the window position so they move with the window
            auto GetScreenPos = [&](std::string name)
            {
                return ImVec2(p.x + nodePositions[name].x, p.y + nodePositions[name].y);
            };

            // A. DRAW ALL CONNECTIONS (Gray Lines)
            for (auto const &[node, neighbors] : myMap->adjList)
            {
                ImVec2 p1 = GetScreenPos(node);
                for (const std::string &neighbor : neighbors)
                {
                    ImVec2 p2 = GetScreenPos(neighbor);
                    // Draw gray line (Thickness 2.0f)
                    draw_list->AddLine(p1, p2, IM_COL32(100, 100, 100, 255), 2.0f);
                }
            }

            // B. DRAW HIGHLIGHTED PATH (Yellow Lines)
            if (currentPath.size() > 1)
            {
                for (size_t i = 0; i < currentPath.size() - 1; i++)
                {
                    ImVec2 p1 = GetScreenPos(currentPath[i]);
                    ImVec2 p2 = GetScreenPos(currentPath[i + 1]);
                    // Draw Yellow line (Thickness 5.0f)
                    draw_list->AddLine(p1, p2, IM_COL32(255, 255, 0, 255), 5.0f);
                }
                ImGui::TextColored(ImVec4(1, 1, 0, 1), "Path Found! Follow the Yellow Brick Road.");
            }

            // C. DRAW NODES (Circles + Text)
            // We draw nodes LAST so they appear on top of the lines
            for (auto const &[name, pos] : nodePositions)
            {
                ImVec2 center = GetScreenPos(name);

                // Draw Circle
                draw_list->AddCircleFilled(center, 20.0f, IM_COL32(0, 100, 255, 255));

                // Draw Text slightly above the circle
                draw_list->AddText(ImVec2(center.x - 20, center.y - 35), IM_COL32(255, 255, 255, 255), name.c_str());
            }

            // Push the layout down so the next section doesn't overlap the drawing
            ImGui::Dummy(ImVec2(0, 600));
        }

        // 5. SCORE AVL TREE SECTION
        if (ImGui::CollapsingHeader("Alien Attack Scores (AVL Tree)"))
        {

            // 1. INPUTS
            static char playerName[128] = "Agent J";
            static int playerScore = 500;

            ImGui::InputText("Agent Name", playerName, IM_ARRAYSIZE(playerName));
            ImGui::InputInt("Score", &playerScore);

            if (ImGui::Button("Submit Score"))
            {
                myScores->addScore(playerScore, std::string(playerName));
            }

            ImGui::Separator();

            // 2. LEADERBOARD (Simple List)
            ImGui::TextColored(ImVec4(1, 1, 0, 1), "--- HIGH SCORES (In-Order Traversal) ---");
            auto leaderboard = myScores->getSortedList();
            for (const auto &entry : leaderboard)
            {
                // Each entry is "Score: Name"
                ImGui::Text("%s", entry.c_str());
            }

            ImGui::Separator();

            // 3. VISUAL TREE DRAWING (The Cool Part)
            ImGui::Text("Tree Structure Visualization:");
            ImDrawList *draw_list = ImGui::GetWindowDrawList();
            ImVec2 startPos = ImGui::GetCursorScreenPos();

            // Recursive Lambda to draw nodes
            // std::function is needed for recursive lambdas
            std::function<void(ScoreNode *, float, float, float)> drawNode =
                [&](ScoreNode *n, float x, float y, float xOffset)
            {
                if (!n)
                    return;

                ImVec2 center(x, y);
                float circleRadius = 18.0f;

                // Draw Left Child Link
                if (n->left)
                {
                    ImVec2 childPos(x - xOffset, y + 60);
                    draw_list->AddLine(center, childPos, IM_COL32(255, 255, 255, 255), 2.0f);
                    drawNode(n->left, childPos.x, childPos.y, xOffset * 0.5f);
                }

                // Draw Right Child Link
                if (n->right)
                {
                    ImVec2 childPos(x + xOffset, y + 60);
                    draw_list->AddLine(center, childPos, IM_COL32(255, 255, 255, 255), 2.0f);
                    drawNode(n->right, childPos.x, childPos.y, xOffset * 0.5f);
                }

                // Draw Current Node
                draw_list->AddCircleFilled(center, circleRadius, IM_COL32(50, 50, 50, 255)); // Dark Grey circle
                draw_list->AddCircle(center, circleRadius, IM_COL32(255, 255, 0, 255));      // Yellow outline

                // Draw Text centered in circle
                std::string label = std::to_string(n->score);
                ImVec2 textSize = ImGui::CalcTextSize(label.c_str());
                draw_list->AddText(ImVec2(x - textSize.x / 2, y - textSize.y / 2), IM_COL32(255, 255, 255, 255), label.c_str());
            };

            // Start drawing from Root
            if (myScores->root)
            {
                // Start X = Middle of window, Start Y = Current cursor + 30
                drawNode(myScores->root, startPos.x + 300, startPos.y + 30, 150.0f);
            }

            // Push layout down so we don't overwrite the tree
            ImGui::Dummy(ImVec2(0, 300));
        }

        // 6. RIDE QUEUE SECTION
        if (ImGui::CollapsingHeader("Harry Potter Ride (Queue - FIFO)"))
        {

            // 1. INPUTS
            static char guestName[128] = "Wizard Student";
            static int ticketNum = 101;

            ImGui::Text("Entrance Gate:");
            ImGui::InputText("Guest Name", guestName, IM_ARRAYSIZE(guestName));

            // ENQUEUE BUTTON
            if (ImGui::Button("Join Line (Enqueue)"))
            {
                myQueue->joinLine(std::string(guestName), ticketNum++);
            }

            ImGui::SameLine();
            ImGui::Dummy(ImVec2(20, 0)); // Spacer
            ImGui::SameLine();

            // DEQUEUE BUTTON (Only active if line has people)
            if (myQueue->count == 0)
                ImGui::BeginDisabled();
            if (ImGui::Button("Admit to Ride (Dequeue)"))
            {
                myQueue->admitGuest();
            }
            if (myQueue->count == 0)
                ImGui::EndDisabled();

            ImGui::Separator();

            // 2. VISUALIZATION
            ImGui::Text("Current Wait Time: %d minutes", myQueue->count * 5); // Fake math for realism

            // Draw the "Ride Vehicle" on the far left
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.5f, 0.0f, 0.5f, 1.0f)); // Purple Color
            ImGui::Button("RIDE\nENTRANCE", ImVec2(80, 50));
            ImGui::PopStyleColor();

            ImGui::SameLine();
            ImGui::Text(" <--- "); // Arrow showing movement direction
            ImGui::SameLine();

            // Draw the Actual Queue
            std::vector<std::string> visuals = myQueue->getLineVisualization();

            if (visuals.empty())
            {
                ImGui::TextDisabled("[ Line is Empty ]");
            }
            else
            {
                // Loop through the queue
                for (const auto &guest : visuals)
                {
                    // Draw Guest Box
                    ImGui::Button(guest.c_str(), ImVec2(150, 30));

                    // Draw link to next person
                    ImGui::SameLine();
                    if (guest != visuals.back())
                    { // Don't draw arrow after the last person
                        ImGui::Text("-");
                        ImGui::SameLine();
                    }
                }
                ImGui::Text("<-- NEW ENTER HERE");
            }
        }

        // 7. Mummy Coaster Builder (TrackStark)
        if (ImGui::CollapsingHeader("Mummy Coaster Builder (Stack - LIFO)"))
        {

            // 1. CONTROLS
            ImGui::Text("Construction Controls:");

            // Three buttons to add different pieces
            if (ImGui::Button("Add Straight"))
                myBuilder->addPiece("Straight Rail");
            ImGui::SameLine();
            if (ImGui::Button("Add Turn"))
                myBuilder->addPiece("Sharp Turn");
            ImGui::SameLine();
            if (ImGui::Button("Add Loop"))
                myBuilder->addPiece("360 Loop");

            ImGui::Dummy(ImVec2(0, 10)); // Space

            // The UNDO Button (Pop)
            if (myBuilder->top == nullptr)
                ImGui::BeginDisabled();

            // Make Undo Red so it stands out
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.2f, 1.0f));
            if (ImGui::Button("UNDO LAST BUILD (Pop)"))
            {
                myBuilder->undoLastPiece();
            }
            ImGui::PopStyleColor();

            if (myBuilder->top == nullptr)
                ImGui::EndDisabled();

            ImGui::Separator();

            // 2. VISUALIZATION (The Stack Tower)
            ImGui::Text("Current Track Stack (Top is Newest):");

            std::vector<std::string> trackList = myBuilder->getTrackCurrentState();

            if (trackList.empty())
            {
                ImGui::TextDisabled("[ No Track Built Yet ]");
            }
            else
            {
                // We iterate through the list.
                // Index 0 is the TOP of the stack (The head of the linked list).
                for (int i = 0; i < trackList.size(); i++)
                {
                    std::string piece = trackList[i];

                    // Draw an Arrow pointing DOWN to show gravity/stacking
                    if (i > 0)
                    {
                        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 40); // Center the arrow roughly
                        ImGui::Text("   |");
                        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 40);
                        ImGui::Text("   v");
                    }

                    // Draw the Box
                    // If it's the TOP item (index 0), give it a Green highlight
                    if (i == 0)
                    {
                        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.7f, 0.2f, 1.0f));
                        ImGui::Button(("TOP: " + piece).c_str(), ImVec2(150, 40));
                        ImGui::PopStyleColor();
                    }
                    else
                    {
                        ImGui::Button(piece.c_str(), ImVec2(150, 40));
                    }
                }
                ImGui::Text("--- GROUND ---");
            }
        }

        ImGui::End();

        // Rendering
        ImGui::Render();
        glViewport(0, 0, (int)io.DisplaySize.x, (int)io.DisplaySize.y);
        glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        SDL_GL_SwapWindow(window);
    }

    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();

    SDL_GL_DeleteContext(gl_context);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}