#ifndef LEXER_HPP
#define LEXER_HPP
#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <cassert>
#include <cstdlib>
#include <cstdint>

namespace crush_lex{
enum token_table{
  ID           , INTEGER      , FLOAT     ,
  IF           , THEN         , ELSE      , 
  WHILE        , DO           , CLASS     , INTEGER_KEY_WORD , FLOAT_KEY_WORD , END_OF_FILE ,
  READ         , WRITE        , RETURN    , INHERITS         , LOCAL          , VOID        ,
  PUBLIC       , PRIVATE      , OR        , AND              , NOT            , END         , 
  EQQ          , NOTEQQ       , LESSER    , GREATER          , LESSQQ         , MAIN        ,
  GEQQ         , ADD          , SUB       , MUL              , DIV            , ASSIGNOP    , 
  OPENPAR      , CLOSEDPAR    , OPENBRACE , CLOSEDBRACE      , OPENBRACKET    , ERROR       , 
  CLOSEDBRACKET, SEMI         , COMMA     , DOT              , COLON          , SCOPE       ,
  BLOCKCOMMENT , INLINECOMMENT, 
};

struct token{                
  token_table        type; 
  std::string        lexeme;
  int                error_line; 
  std::string        error_message; 
  token() :          type(token_table::ERROR), lexeme(""), error_line(1) {} 
  token(token_table type_in, std::string lexeme_in, int error_line_in, std::string error_message_in = "")
    :
    type(type_in), lexeme(lexeme_in), error_line(error_line_in), error_message(error_message_in){}
};

enum state_table{
  start_state             , id_state               , int_nonzero_state         , int_zero_state          , 
  fraction_dot_state      , fraction_zero_state    , fraction_nonzero_state    , fraction_trailing_state , 
  exponential_start_state , exponential_sign_state , exponential_nonzero_state , exponential_zero_state  , 
  slash_start_state       , inline_comment_state   , block_comment_state       , block_comment_end_state , 
};

class lexer{
public:
  int           curr_line = 1;
  std::ifstream source_file; 
/* 
* 0: lexer construction prodcedure 
* 1: Construct a set of REs that define the form of any valid token 
* 2: Derive an NFA from the REs - thompsons construction 
* 3: Derive a DFA from the NFA  - rabin-scott powerset construction 
* 4: Translate the DFA to a state transition table
* 5: Implement the table
* 6: Implement the algorithm that reads the stream of characters and creates a stream of tokens according
*    to the DFA represented by the state transition table
* Regex -> NDFA -> DFA -> transition table -> code implementation
*/
  // extracts the next token when called by the lexer
  token       next_token       ();
  // reads the next char in the input program 
  bool next_character          (char &curr_char);
  bool peek_next_character     (char &curr_char); 
  // backs up one character in the input file in case the next character is read; this is to solve ambiguity  
  void backup_character        (char curr_char);
  void set_line                (const int line_in){ curr_line = line_in; }

  static std::string token_to_string (const token_table &token_type);
  static void        print_token     (const token       &token, std::ostream &output_stream); 

};

}; //namespace
#endif 
