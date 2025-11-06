#include "spellcheck.h"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <ranges>
#include <set>
#include <vector>

template <typename Iterator, typename UnaryPred>
std::vector<Iterator> find_all(Iterator begin, Iterator end, UnaryPred pred);

Corpus tokenize(std::string& source) {
  /* TODO: Implement this method */

  auto space = find_all(source.begin(), source.end(), isspace);
  Corpus tokens;

  std::transform(space.begin(), space.end() - 1, space.begin() + 1, 
                std::inserter(tokens, tokens.end()), 
                      [&source](auto it1, auto it2) {return Token { source, it1, it2 };});
  
    std::erase_if(tokens, 
                [] (Token token) {
                  return token.content.empty();
                }
                );
  return tokens;
} 

std::set<Misspelling> spellcheck(const Corpus& source, const Dictionary& dictionary) {
  /* TODO: Implement this method */
  namespace rv = std::ranges::views;
   auto view = source | rv::filter([&dictionary] (Token token) {
    return !dictionary.contains(token.content);
  }) | rv::transform([&dictionary] (Token token) -> Misspelling {
    auto view = dictionary | rv::filter([token] (std::string str) {
      return levenshtein(token.content, str) == 1;
    });
    std::set<std::string> suggestions(view.begin(), view.end());
    return Misspelling { token, suggestions };
  }) | rv::filter([] (Misspelling miss) {return !miss.suggestions.empty();});

  return std::set<Misspelling> (view.begin(), view.end());

};

/* Helper methods */

#include "utils.cpp"