#pragma once

#include <exception>

class FileIsNotBmpException : public std::exception {};
class FileCouldNotOpenException : public std::exception {};
class DirectoryDoesNotExistException : public std::exception {};
class WrongArgumentsException : public std::exception {};