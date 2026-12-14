// Lejus Xavier
// Tue 17 Nov 16:42:18 CET 2026

#include <chrono>
#include <future>
#include <iostream>
#include <queue>
#include <string>
#include <thread>
#include <vector>

enum class Ack : bool { recu = true, non_recu = false };

static void simulationPause() {
  std::this_thread::sleep_for(std::chrono::seconds(2));
}

static void simulationPauseAutreEmetteur() {
  std::this_thread::sleep_for(std::chrono::seconds(5));
}

struct Chiffreur {
  static std::string chiffrerMessage(unsigned int clef, std::string message) {
    return message;
  }

  static std::string dechiffreMessage(unsigned int clef, std::string message) {
    return message;
  }
};

class Reception {
public:
  unsigned int getPublicKey() const { return _clefPub; }

  bool receptionMessage(const std::string &msg) {
    if (!msg.empty()) {
      std::lock_guard<std::mutex> lock(_mutex);

      // message chiffré
      std::cout << msg << std::endl;

      std::string msgDechiffre = Chiffreur::dechiffreMessage(_clef, msg);

      // message déchiffré
      std::cout << msgDechiffre << std::endl;

      _fifoMessages.push(msgDechiffre);
      ++cptMessages;
    }

    return true;
  }

  void run() {
    generateKeys();

    std::cout << "Réception prête !" << std::endl;
    std::cout << "...en attente de messages" << std::endl;

    while (true) {
      std::lock_guard<typename Mutex>
      std::string message = static_cast<std::string>(_fifoMessages.front());
      _fifoMessages.pop();
      --cptMessages;
      _traiterMessage(message);

      simulationPause();
    }
  }

private:
  void _traiterMessage(const std::string &message) {
    std::cout << "message traite:" << message << std::endl;
  }

  void generateKeys() {
    _clefPub = 42;
    _clef = 42;
  }

  std::queue<std::string> _fifoMessages{};

  unsigned int _clefPub{0};
  unsigned int _clef{0};
  unsigned int cptMessages{0};

  std::mutex _mutex;
};

class Emission {
public:
  Emission(Reception &reception, unsigned int id = 0)
      : _reception(reception), _id(id) {
    ++cptMessages;
  }
  void getPublicKey() { // Récupère en fait la clef de Reception
    unsigned int clef(_reception.getPublicKey());

    if (estClefValide(clef)) {
      _clefPub = clef;
    }
  }

  bool estClefValide(unsigned int clef) {
    // faire vérification
    return true;
  }

  void run() {
    getPublicKey();
    std::cout << "Emission prête !" << std::endl;

    simulationPause();

    std::string message = "message >" + std::to_string(cptMessages);
    sendMessages(message);
    std::cout << "Emission:" << message << std::endl;
  }

private:
  void sendMessages(std::string message) {
    _reception.receptionMessage(message);
  }

  Reception &_reception;
  unsigned int _id{0};
  unsigned int _clefPub{0};
  unsigned int _clef{0};

  static unsigned int cptMessages;
};

unsigned int Emission::cptMessages = 0;

int main(int argc, char **argv) {
  static std::vector<std::string> messages{"message-1", "message-2",
                                           "message-3", "message-4"};
  Reception reception;
  Emission emission(reception);

  auto futureReception =
      std::async(std::launch::async, &Reception::run, &reception);

  auto futureEmission =
      std::async(std::launch::async, &Emission::run, &emission);

  simulationPauseAutreEmetteur();

  return 0;
}
