CMAKE_MINIMUM_REQUIRED(VERSION 3.10)
PROJECT (TENIS)

INCLUDE_DIRECTORIES(${PROJECT_SOURCE_DIR}/include)

SET(COMMON_SRCS_Cliente
    src/MundoCliente.cpp
    src/Esfera.cpp
    src/Plano.cpp
    src/Raqueta.cpp
    src/Vector2D.cpp
    src/Socket.cpp
)
SET(COMMON_SRCS_Servidor
    src/MundoServidor.cpp
    src/Esfera.cpp
    src/Plano.cpp
    src/Raqueta.cpp
    src/Vector2D.cpp
    src/Socket.cpp
)

ADD_EXECUTABLE(Servidor src/Servidor.cpp ${COMMON_SRCS_Servidor})
ADD_EXECUTABLE(Cliente src/Cliente.cpp ${COMMON_SRCS_Cliente})
ADD_EXECUTABLE(logger src/logger.cpp)
ADD_EXECUTABLE(bot src/bot.cpp)

TARGET_LINK_LIBRARIES(Servidor glut GL GLU pthread)
TARGET_LINK_LIBRARIES(Cliente glut GL GLU pthread)
