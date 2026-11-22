#include <iostream>
#include <string>
#include <stdexcept>

int inputMovieId()
{
  int id;
  std::cin >> id;
  return id;
}

class Movie
{
private:
  int id;
  std::string title;
  int duration;
  int ageRating;
public:
  Movie() : id(0), title("Неизвестно"), duration(0), ageRating(0) {}

  Movie(int id, const std::string& title, int duration, int ageRating)
      : id(id), title(title),  duration(duration), ageRating(ageRating)
  {
    if (id <= 0)
    {
      throw std::invalid_argument("ID фильма должен быть больше нуля");
    }

    if (title.empty())
    {
      throw std::invalid_argument("Название фильма не должно быть пустым");
    }
    
    if (duration <= 0)
    {
      throw std::invalid_argument("Продолжительность должна быть больше нуля");
    }
    
    if (ageRating < 0 || ageRating > 18)
    {
      throw std::invalid_argument("Возрастной рейтинг должен быть от 0 до 18");
    }  
  }

  int getId() const
  {
    return id;
  }

  const std::string& getTitle() const
  {
    return title;
  }

  int getDuration() const
  {
    return duration;
  }

  int getAgeRating() const
  {
    return ageRating;
  }

  void display() const
  {
    std::cout << "ID фильма: " << id << '\n'
              << "Название: " << title << '\n'
              << "Продолжительность: " << duration << " мин.\n"
              << "Возрастной рейтинг: " << ageRating << "+\n";
  }
};

class Cinema
{
private:
  Movie* movies;
  int movieCount;
  int capacity;
  
  void resize()
  {
    int newCapacity = capacity * 2;
    Movie* newMovies = new Movie[newCapacity];
  
    for (int i = 0; i < movieCount; i++)
    {
      newMovies[i] = movies[i];
    }
    
    delete [] movies;
  
    movies = newMovies;
    capacity = newCapacity;
  }

public:
  Cinema()
        : movies(new Movie[2]), movieCount(0), capacity(2)
  {}

  ~Cinema()
  {
    delete [] movies;
  }

  Movie* findMovie(int id)
  {
    for (int i = 0; i < movieCount; i++)
    {
      if (movies[i].getId() == id)
      {
        return &movies[i];
      }
    }
    
    return nullptr;
  }

  void addMovie(const Movie& movie)
  {
    if (findMovie(movie.getId()) != nullptr)
    {
      throw std::invalid_argument("Фильм с таким ID уже существует");
    }
    
    if (movieCount == capacity)
    {
      resize();
    }
    
    movies[movieCount] = movie;
    movieCount++;
  }

  void removeMovie(int id)
  {
    int index = -1;

    for (int i = 0; i < movieCount; i++)
    {
      if (movies[i].getId() == id)
      {
        index = i;
        break;
      }
    }
    
    if (index == -1)
    {
      std::cout << "Фильм с таким ID не найден.\n";
      return;
    }
    
    for (int i = index; i < movieCount - 1; i++)
    {
      movies[i] = movies[i + 1];
    }
    
    movieCount--;

    std::cout << "Фильм успешно удалён.\n";
  }

  void displayMovies() const
  {
    if (movieCount == 0)
    {
      std::cout << "Каталог фильмов пуст.\n";
      return;
    }
    
    for (int i = 0; i < movieCount; i++)
    {
      movies[i].display();
    }
  }

  int getMovieCount() const
  {
    return movieCount;
  }

  int getCapacity() const
  {
    return capacity;
  }
};

class Session
{
private:
  int id;
  int movieId;
  std::string startTime;
  int totalSeats;
  int availableSeats;
public:
  Session() : id(0), movieId(0), startTime("Неизвестно"), totalSeats(0), availableSeats(0)
  {}

  Session(int id, int movieId, const std::string& startTime, int totalSeats, int availableSeats)
        : id(id), movieId(movieId), startTime(startTime), totalSeats(totalSeats), availableSeats(availableSeats)
  {
    if (id <= 0)
    {
      throw std::invalid_argument("ID сеанса должен быть больше нуля");
    }

    if (movieId <= 0)
    {
      throw std::invalid_argument("ID фильма должен быть больше нуля");
    }

    if (startTime.empty())
    {
      throw std::invalid_argument("Время начала сеанса не должно быть пустым");
    }

     if (totalSeats <= 0)
      {
        throw std::invalid_argument("Количество мест должно быть больше нуля");  
      }
      
      if (availableSeats < 0 || availableSeats > totalSeats)
      {
        throw std::invalid_argument("Некорректное количество свободных мест");
      }  
  }

  int getId() const
  {
    return id;
  }

  int getMovieId() const
  {
    return movieId;
  }

  const std::string& getStartTime() const
  {
    return startTime;
  }

  int getTotalSeats() const
  {
    return totalSeats;
  }

  int getAvailableSeats() const
  {
    return availableSeats;
  }

  void display() const
  {
    std::cout << "ID сеанса: " << id << '\n'
              << "ID фильма: " << movieId << '\n'
              << "Время начала: " << startTime << '\n'
              << "Всего мест: " << totalSeats << '\n'
              << "Свободных мест: " << availableSeats << '\n';
  }
};

class SessionManager
{
private:
  Session* sessions;
  int sessionCount;
  int capacity;

  void resize()
  {
    int newCapacity = capacity * 2;
    Session* newSessions = new Session[newCapacity];

    for (int i = 0; i < sessionCount; i++)
    {
      newSessions[i] = sessions[i];
    }

    delete [] sessions;

    sessions = newSessions;
    capacity = newCapacity;
  }
public:
  SessionManager() : sessions(new Session[2]), sessionCount(0), capacity(2)
  {}

  ~SessionManager()
  {
    delete [] sessions;
  }

  Session* findSession(int id)
  {
    for (int i = 0; i < sessionCount; i++)
    {
      if (sessions[i].getId() == id)
      {
        return &sessions[i];
      }
    }

    return nullptr;
  }

  void addSession(const Session& session)
  {
    if (findSession(session.getId()) != nullptr)
    {
      throw std::invalid_argument("Сеанс с таким ID уже существует");
    }
  
    if (sessionCount == capacity)
    {
      resize();
    }
  
    sessions[sessionCount] = session;
    sessionCount++;
  }

  bool hasSessionsForMovie(int movieId) const
  {
    for (int i = 0; i < sessionCount; i++)
    {
      if (sessions[i].getMovieId() == movieId)
      {
        return true;
      }
    }

    return false;
  }

  void removeSession(int id)
  {
    for (int i = 0; i < sessionCount; i++)
    {
      if (sessions[i].getId() == id)
      {
        for (int j = i; j < sessionCount - 1; j++)
        {
          sessions[j] = sessions[j + 1];
        }

        sessionCount--;

        std::cout << "Сеанс успешно удалён.\n";
        return;
      }
    }

    std::cout << "Сеанс с таким ID не найден.\n";
  }

  void displaySessions() const
  {
    if (sessionCount == 0)
    {
      std::cout << "Список сеансов пуст.\n";
      return;
    }
  
    for (int i = 0; i < sessionCount; i++)
    {
      sessions[i].display();
      std::cout << "-------------------------\n";
    }
  }

  int getCapacity() const
  {
    return capacity;
  }

  int getSessionCount() const
  {
    return sessionCount;
  }
};

void addMovie(Cinema& cinema)
{
  int id;
  std::string title;
  int duration;
  int ageRating;

  std::cout << "Введите ID фильма: ";
  std::cin >> id;

  while (id <= 0 || cinema.findMovie(id) != nullptr)
  {
    if (id <= 0)
    { 
      std::cout << "Ошибка: ID фильма должен быть больше нуля.\n";
    }else
    {
      std::cout << "Ошибка: фильм с таким ID уже существует.\n";
    }

    std::cout << "Введите ID фильма: ";
    std::cin >> id;
  }

  std::cin.ignore();

  std::cout << "Введите название фильма: ";
  std::getline(std::cin, title);

  while (title.empty())
  {
    std::cout << "Ошибка: название фильма не должно быть пустым.\n";
    std::cout << "Введите название фильма: ";
    std::getline(std::cin, title);
  }

  std::cout << "Введите продолжительность фильма (мин.): ";
  std::cin >> duration;

  while (duration <= 0)
  {
    std::cout << "Ошибка: продолжительность должна быть больше нуля.\n";
    std::cout << "Введите продолжительность фильма (мин.): ";
    std::cin >> duration;
  }

  std::cout << "Введите возрастной рейтинг: ";
  std::cin >> ageRating;

  while (ageRating < 0 || ageRating > 18)
  {
    std::cout << "Ошибка: возрастной рейтинг должен быть от 0 до 18.\n";
    std::cout << "Введите возрастной рейтинг: ";
    std::cin >> ageRating;
  }

  try
  {
    Movie movie(id, title, duration, ageRating);
    cinema.addMovie(movie);
    
    std::cout << "Фильм успешно добавлен.\n";
  }
  catch (const std::invalid_argument& error)
  {
    std::cout << "Ошибка: " << error.what() << '\n';
  }
}

void addSession(Cinema& cinema, SessionManager& sessionManager)
{
  int movieId;
  int sessionId;
  std::string startTime;
  int totalSeats;
  
  std::cout << "Введите ID фильма: ";
  std::cin >> movieId;
  
  Movie* movie = cinema.findMovie(movieId);
  
  if (movie == nullptr)
  {
    std::cout << "Ошибка: фильм с таким ID не найден.\n";
    return;
  }
  
  std::cout << "Введите ID сеанса: ";
  std::cin >> sessionId;
  
  std::cout << "Введите время начала сеанса: ";
  std::cin >> startTime;
  
  std::cout << "Введите количество мест: ";
  std::cin >> totalSeats;
  
  try
  {
    Session session(sessionId, movieId, startTime, totalSeats, totalSeats);
    
    sessionManager.addSession(session);
    
    std::cout << "Сеанс успешно добавлен.\n";
  }
  catch (const std::invalid_argument& error)
  {
    std::cout << "Ошибка: " << error.what() << '\n';
  }
}

void removeMovie(Cinema& cinema, SessionManager& sessionManager)
{
  std::cout << "Введите ID фильма для удаления: ";
  int id = inputMovieId();

  if (cinema.findMovie(id) == nullptr)
  {
    std::cout << "Фильм с таким ID не найден.\n";
    return;
  }

  if (sessionManager.hasSessionsForMovie(id))
  {
    std::cout << "Невозможно удалить фильм: для него существуют киносеансы.\n";
    return;
  }

  cinema.removeMovie(id);
}

void showAdministratorMenu(Cinema& cinema, SessionManager& sessionManager)
{
  int choice = -1;

  while (choice != 0)
  {
    std::cout << "\n"
              << "========== МЕНЮ АДМИНИСТРАТОРА ==========\n\n"
              << "1. Добавить фильм\n"
              << "2. Показать все фильмы\n"
              << "3. Удалить фильм\n"
              << "4. Добавить киносеанс\n"
              << "5. Показать все киносеансы\n"
              << "6. Удалить киносеанс\n"
              << "0. Назад\n\n"
              << "Выберите действие: ";

    std::cin >> choice;

    switch (choice)
    {
    case 1:
      addMovie(cinema);
      break;

    case 2:
      cinema.displayMovies();
      break;

    case 3:
      removeMovie(cinema, sessionManager);
      break;

    case 4:
      addSession(cinema, sessionManager);
      break;

    case 5:
      sessionManager.displaySessions();
      break;

    case 6:
    {
      std::cout << "Введите ID сеанса для удаления: ";
      int id = inputMovieId();
      sessionManager.removeSession(id);
      break;
    }

    case 0:
      std::cout << "Назад.\n";
      break;

    default:
      std::cout << "Неверный пункт меню.\n";
      break;
    }
  }
}

void showUserMenu(Cinema& cinema)
{
  int choice = -1;

  while (choice != 0)
  {
    std::cout << "\n"
              << "========== МЕНЮ ПОЛЬЗОВАТЕЛЯ ==========\n\n"
              << "1. Показать каталог фильмов\n"
              << "2. Найти фильм по ID\n"
              << "0. Назад\n\n"
              << "Выберите действие: ";

    std::cin >> choice;

    switch (choice)
    {
    case 1:
       cinema.displayMovies();
      break;
    
    case 2:
    {
      std::cout << "Введите ID фильма: ";
      int id = inputMovieId();
      Movie* movie = cinema.findMovie(id);

      if (movie != nullptr)
      {
        movie->display();
      }else
      {
        std::cout << "Фильм с таким ID не найден.\n";
      }
    }
      break;
    
    case 0:
      std::cout << "Назад.\n";
      break;
    
    default:
      std::cout << "Неверный пункт меню.\n";
      break;
    }    
  }
}

void showMainMenu(Cinema& cinema, SessionManager& sessionManager)
{
  int choice = -1;

  while (choice != 0)
  {
    std::cout << "\n"
              << "========== СИСТЕМА БРОНИРОВАНИЯ КИНО ==========\n\n"
              << "1. Администратор\n"
              << "2. Пользователь\n"
              << "0. Выход\n\n"
              << "Выберите действие: ";

    std::cin >> choice;

    switch (choice)
    {
    case 1:
      showAdministratorMenu(cinema, sessionManager);
      break;

    case 2:
      showUserMenu(cinema);
      break;

    case 0:
      std::cout << "Выход.\n";
      return;

    default:
      std::cout << "Неверный пункт меню.\n";
      break;
    }
  }
}

int main()
{
  Cinema cinema;
  SessionManager sessionManager;

  showMainMenu(cinema, sessionManager);
}