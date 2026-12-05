#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

const int COMMAND_INDEX = 0;
const string LISTEN_SONG = "listen_song";
const string CREATE_PLAYLIST = "create_playlist";
const string LISTEN_PLAYLIST = "listen_playlist";
const string RECOMMEND_SONG = "recommend_song";
const string SPACE = " ";
const string RANDOM_NAME = "abcdefghijk";

struct Song
{
    string Name;
    int ID;
    int Year;
    string Genre;
    string Artist;
};

struct User
{
    string Username;
    map<int, int> Music_History;
    string Favorite_Genre;
};

struct Playlist
{
    string playlist_name;
    string creator_username;
    vector<pair<Song, int>> playlist_songs;  // song -> score
};

void parseMusicHistoryString(string disorganized_music_history, User& user)
{
    stringstream history_stream(disorganized_music_history);
    string pair;
    while(getline(history_stream, pair, ';'))
    {
        stringstream pair_stream(pair);
        string id, play_counts;
        getline(pair_stream, id, ':');
        getline(pair_stream, play_counts);
        user.Music_History.insert({stoi(id), stoi(play_counts)});
    }
}

void loadUsersFromCSV(const string& users_file_path, vector<User>& users)
{
    ifstream users_file(users_file_path);
    string line;
    getline(users_file, line);  // Skip the header line
    while(getline(users_file, line))
    {
        stringstream line_stream(line);
        string field;
        vector<string> user_info;

        while(getline(line_stream, field, ','))
        {
            user_info.push_back(field);
        }

        User user;
        user.Username = user_info[0];
        string disorganized_music_history = user_info[1];
        parseMusicHistoryString(disorganized_music_history, user);
        user.Favorite_Genre = user_info[2];

        users.push_back(user);
    }
}

void loadSongsFromCSV(const string& songs_file_path, vector<Song>& songs)
{
    ifstream songs_file(songs_file_path);
    string line;
    getline(songs_file, line);
    while(getline(songs_file, line))
    {
        stringstream line_stream(line);
        string field;
        vector<string> song_info;

        while(getline(line_stream, field, ','))
        {
            song_info.push_back(field);
        }

        Song song;
        song.Name = song_info[0];
        song.ID = stoi(song_info[1]);
        song.Year = stoi(song_info[2]);
        song.Genre = song_info[3];
        song.Artist = song_info[4];

        songs.push_back(song);
    }
}

void loadAllDataFromFiles(const string& songs_file_path, const string& users_file_path, vector<Song>& songs, vector<User>& users)
{
    loadSongsFromCSV(songs_file_path, songs);
    loadUsersFromCSV(users_file_path, users);    
}

vector<string> extractInputWords(string input)
{
    istringstream iss(input);
    string temp_word;
    vector<string> input_words;
    while(iss >> temp_word)
    {
      input_words.push_back(temp_word);
    }
    return input_words;
}

void increaseListenCount(string username, int song_id, vector<Song>& songs, vector<User>& users)
{
    for(User& user: users)
    {
        if(user.Username == username)
        {
            user.Music_History[song_id] += 1;
            break;
        }
    }
}

void listenSong(const vector<string> input_words, vector<Song>& songs, vector<User>& users)
{
    string username = input_words[1];
    int song_id =  stoi(input_words[2]);

    increaseListenCount(username, song_id, songs, users);
                
    string song_name;
    for(const Song& song : songs)
    {
        if(song.ID == song_id)
        {
            song_name = song.Name;
            break;
        }
    }

    cout << username << " listened to " << song_name << "!" << endl;
}

vector<int> extractAllSongsIDs(const vector<Song>& songs)
{
    vector<int> songs_id;
    for(const Song& song: songs)
    {
        songs_id.push_back(song.ID);
    }
    
    return songs_id;
}

Playlist createListWithUnlistenedSongs(const string& playlist_name, const string& creator_username, vector<User>& users, vector<int> songs_id)
{
    Playlist playlist;
    playlist.creator_username = creator_username;
    playlist.playlist_name = playlist_name;

    for(User& user: users)
    {
        if(user.Username == creator_username)
        {
            for(int id : songs_id)
            {
                if(user.Music_History.find(id) == user.Music_History.end())
                {
                    Song temp;
                    temp.ID = id;
                    playlist.playlist_songs.push_back({temp, 0});
                }
            }
            break;
        }
    }

    return playlist;
}

void fillPlaylistSongsInfo(Playlist& playlist, vector<Song>& songs)
{
    for(auto& [chosen_song, score] : playlist.playlist_songs)
    {
        for(const Song& song : songs)
        {
            if(song.ID == chosen_song.ID)
            {
                chosen_song.Name = song.Name;
                chosen_song.Artist = song.Artist;
                chosen_song.Genre = song.Genre;
                chosen_song.Year = song.Year;
                break;
            }
        }
    }
}

void setScoreForPlaylistSongs(const string& creator_username, Playlist& playlist, const vector<User>& users, const vector<Song>& songs)
{
    for(auto& [chosen_song, score] : playlist.playlist_songs)
    {
        for (const User& user: users)
        {
            if (user.Username == creator_username)
            {
                for (const auto& [listened_id, play_count] : user.Music_History)
                {
                    auto it = find_if(songs.begin(), songs.end(),
                                      [listened_id](const Song& s){ return s.ID == listened_id; });

                    if (it != songs.end())
                    {
                        if (chosen_song.Artist == it->Artist)
                            score += play_count;
                        if (chosen_song.Genre == it->Genre)
                            score += play_count;
                        if (chosen_song.Year == it->Year)
                            score += play_count;
                    }
                }

                if (user.Favorite_Genre == chosen_song.Genre)
                {
                    score += 5;
                }
                break;
            }
        }
    }
}

void sortPlaylistSongs(Playlist& playlist)
{
    sort(playlist.playlist_songs.begin(), playlist.playlist_songs.end(), [](const pair<Song, int>& a, const pair<Song, int>& b) {
        if (a.second != b.second)
            return a.second > b.second;
        return a.first.Name < b.first.Name; 
    });
}

void printPlaylistSongs(string playlist_name, int songs_count, Playlist& playlist)
{
    cout << playlist_name << ":\n";
    for(int i = 0 ; i < songs_count ; i++)
    {
        cout << playlist.playlist_songs[i].first.Name << " " 
             << playlist.playlist_songs[i].first.Artist << " "
             << playlist.playlist_songs[i].first.Year << " "
             << playlist.playlist_songs[i].first.Genre << endl; 
    }
}

void createPlaylist(const vector<string> input_words, vector<Song>& songs, vector<User>& users, vector<Playlist>& playlists)
{
    string playlist_name = input_words[1];
    string creator_username = input_words[2];
    int songs_count = stoi(input_words[3]);
    
    Playlist playlist;

    vector<int> songs_id;
    songs_id = extractAllSongsIDs(songs);
    
    playlist = createListWithUnlistenedSongs(playlist_name, creator_username, users, songs_id);

    fillPlaylistSongsInfo(playlist, songs);

    setScoreForPlaylistSongs(creator_username, playlist, users, songs);

    sortPlaylistSongs(playlist);
    
    printPlaylistSongs(playlist_name, songs_count, playlist);
             
    playlists.push_back(playlist);
}

vector<int> findPlaylistSongIDs(const vector<string>& input_words, vector<Playlist>& playlists)
{
    string playlist_name = input_words[2];
    string creator_username = input_words[3];

    vector<int> playlist_song_ids;

    for(const Playlist& playlist : playlists)
    {
        if(playlist.playlist_name == playlist_name && playlist.creator_username == creator_username)
        {
            for(const auto& [song, score] : playlist.playlist_songs)
            {
                playlist_song_ids.push_back(song.ID);
            }
            break;
        }
    }

    return playlist_song_ids;
}

void updatePlayCount(const string& listener_username, vector<User>& users, const vector<int>& playlist_song_ids)
{
    for (User& user : users)
    {
        if (user.Username == listener_username)
        {
            for (int id : playlist_song_ids)
            {
                user.Music_History[id] += 1;
            }
            break;
        }
    }
}

void printPlaylistListenLog(const vector<string>& input_words)
{
    string listener_username = input_words[1];
    string playlist_name = input_words[2];
    cout << listener_username << " listened to the " << playlist_name << " playlist!" << endl;
}

void listenPlaylist(const vector<string>& input_words, vector<Song>& songs, vector<User>& users, vector<Playlist>& playlists)
{
    string listener_username = input_words[1];
    string playlist_name = input_words[2];
    string creator_username = input_words[3];

    vector<int> playlist_song_ids;
    playlist_song_ids = findPlaylistSongIDs(input_words, playlists);

    updatePlayCount(listener_username, users, playlist_song_ids);

    printPlaylistListenLog(input_words);
        
}

bool hasExistingPlaylist(const string& username, vector<Playlist>& playlists)
{
    for(Playlist& playlist : playlists)
    {
        if(playlist.creator_username == username)
        {
            return true;
        }
    }

    return false;
}

Song findTopScoredSong(vector<Playlist>& playlists, const string& username)
{
    Song recommended_song;
    int max_score = -1;
    for(Playlist& playlist : playlists)
    {
        for(const auto& [song, score] : playlist.playlist_songs)
        {
            if(score > max_score && playlist.creator_username == username)
            {
                max_score = score;
                recommended_song = song;
            }
        }
    }

    return recommended_song;
}

void recommendSong(const vector<string>& input_words, vector<Song>& songs,
                   vector<User>& users, vector<Playlist>& playlists)
{
    string username = input_words[1];

    Playlist temp_list;
    vector<int> songs_id = extractAllSongsIDs(songs);
    temp_list = createListWithUnlistenedSongs(RANDOM_NAME, username, users, songs_id);
    fillPlaylistSongsInfo(temp_list, songs);
    setScoreForPlaylistSongs(username, temp_list, users, songs);
    sortPlaylistSongs(temp_list);

    auto it_playlist = find_if(playlists.begin(), playlists.end(),
                               [&](const Playlist& p){ return p.creator_username == username; });
    if (it_playlist != playlists.end())
        *it_playlist = temp_list;
    else
        playlists.push_back(temp_list);

    Song recommended_song;
    recommended_song = findTopScoredSong(playlists, username);

    cout << "Recommended song for " << username << ":\n"
         << recommended_song.Name << SPACE << recommended_song.Artist << SPACE
         << recommended_song.Year << SPACE << recommended_song.Genre << endl;
}



void processCommands(vector<Song>& songs, vector<User>& users, vector<Playlist>& playlists)
{
    string input;
    while(getline(cin, input))
    {
        vector<string> input_words;
        input_words = extractInputWords(input);

        if(input_words[COMMAND_INDEX] == LISTEN_SONG)
        {
            listenSong(input_words, songs, users);
        }

        if(input_words[COMMAND_INDEX] == CREATE_PLAYLIST)
        {
            createPlaylist(input_words, songs, users, playlists);
        }
        if(input_words[COMMAND_INDEX] == LISTEN_PLAYLIST)
        {
            listenPlaylist(input_words, songs, users, playlists);
        }

        if(input_words[COMMAND_INDEX] == RECOMMEND_SONG)
        {
            recommendSong(input_words, songs, users, playlists);
        }
    }
}

int main (int argc, char* argv[])
{
    string songs_file_path = argv[1];
    string users_file_path = argv[2];
    
    vector<Song> songs;
    vector<User> users;
    vector<Playlist> playlists;

    loadAllDataFromFiles(songs_file_path, users_file_path, songs, users);
    processCommands(songs, users, playlists);
}
