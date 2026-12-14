/*---------------------------------------------------------------------------*\
                          ____  _ _ __ _ __  ___ _ _
                         |_ / || | '_ \ '_ \/ -_) '_|
                         /__|\_, | .__/ .__/\___|_|
                             |__/|_|  |_|
\*---------------------------------------------------------------------------*/
#include "nullcommands.h"
#include "utils/messages.h"
#include "Zypper.h"
#include "configtest.h"
#include "utils/flags/flagtypes.h"
#include "commands/search/search.h"

MooCmd::MooCmd( std::vector<std::string> &&commandAliases_r ) :
  ZypperBaseCommand (
    std::move( commandAliases_r ),
    // translators: command synopsis; do not translate lowercase words
    _("moo"),
    // translators: command summary
    _("Show an animal."),
    // translators: command description
    _("Show an animal."),
    DisableAll
  )
{ }

int MooCmd::execute(Zypper &zypper, const std::vector<std::string> &)
{
  // TranslatorExplanation this is a hedgehog, paint another animal, if you want
  zypper.out().info(_("   \\\\\\\\\\\n  \\\\\\\\\\\\\\__o\n__\\\\\\\\\\\\\\'/_"));
  return ZYPPER_EXIT_OK;
}

PineappleCmd::PineappleCmd( std::vector<std::string> &&commandAliases_r ) :
  ZypperBaseCommand (
    std::move( commandAliases_r ),
    // translators: command synopsis; do not translate lowercase words
    _("pineapple [OPTIONS]"),
    _("Show a bromeliad."),
    _("Discover the Super Bromeliad Powers of Zypper."),
    DisableAll
  )
{ }

ZyppFlags::CommandGroup PineappleCmd::cmdOptions() const
{
  auto that = const_cast<PineappleCmd *>(this);
  return {{
    { "grill", '\0', ZyppFlags::NoArgument,
      ZyppFlags::BoolType( &that->_grill, ZyppFlags::StoreTrue, _grill ),
      _("Grill the pineapple.") },
    { "pizza", '\0', ZyppFlags::NoArgument,
      ZyppFlags::BoolType( &that->_pizza, ZyppFlags::StoreTrue, _pizza ),
      _("Serve pineapple and Canadian bacon on pizza.") }
  }};
}

void PineappleCmd::doReset()
{
  _grill = false;
  _pizza = false;
}

int PineappleCmd::execute( Zypper &zypper, const std::vector<std::string> &positionalArgs_r )
{
  if ( !positionalArgs_r.empty() )
  {
    report_too_many_arguments( help() );
    return ZYPPER_EXIT_ERR_INVALID_ARGS;
  }

  ColorStream crown( ansi::Color::BrightGreen );
  crown << R"(     \  |  /
      \ | /
       \|/)";

  ColorStream fruit( ansi::Color::BrightYellow );

  if ( _grill )
    fruit << R"(     .-----.
    /=======\
   | X X X X |
   |=========|
   | X X X X |
    \=======/
     '-----')";
  else
    fruit << R"(     .-----.
    / X X X \
   | X X X X |
   |X X X X X|
   | X X X X |
    \ X X X /
     '-----')";

  zypper.out().info( crown.str() );
  zypper.out().info( fruit.str() );

  zypper.out().info( _("All pineapples are bromeliads.") );
  zypper.out().info( _("Not all bromeliads are pineapples.") );

  if ( _grill )
    zypper.out().info( _("Bromeliad successfully caramelized.") );

  if ( _pizza )
  {
    ColorStream pizza( ansi::Color::Yellow );
    const char * artwork =
      "          .-----------.\n"
      "       .-'             '-.\n"
      "     .'   #   @   ~   #   '.\n"
      "    /   @   ~   #   @   ~   \\\n"
      "   |  #   @   ~   #   @   #  |\n"
      "   |  ~   #   @   ~   #   @  |\n"
      "    \\   @   ~   #   @   ~   /\n"
      "     '.   #   @   ~   #   .'\n"
      "       '-._____________.-'";

    auto currentColor = ansi::Color::Yellow;

    for ( const char * c = artwork; *c; ++c )
    {
      auto color = currentColor;

      switch ( *c )
      {
        case '#':
          color = ansi::Color::BrightYellow;
          break;
        case '@':
          color = ansi::Color::BrightRed;
          break;
        case '~':
          color = ansi::Color::White;
          break;
        case ' ':
        case '\\n':
          break;
        default:
          color = ansi::Color::Yellow;
          break;
      }

      if ( color != currentColor )
      {
        pizza << color;
        currentColor = color;
      }

      pizza << *c;
    }

    zypper.out().info( pizza.str() );
    zypper.out().info( _("Resolving culinary dependencies...") );
    zypper.out().info( _("Pineapple, Canadian bacon, mozzarella and pizza dough.") );
    zypper.out().info( _("Some bromeliads belong on pizza.") );
  }

  ColorStream powers( ansi::Color::BrightGreen );
  powers << _("This Zypper has Super Bromeliad Powers.");
  zypper.out().info( powers.str() );

  zypper.out().info( _pizza ? _("Nothing to do. Dinner is served.") :
                     _grill ? _("Nothing to do. Except eat.") :
                              _("Nothing to do.") );

  return ZYPPER_EXIT_OK;
}

WhatProvidesCmd::WhatProvidesCmd( std::vector<std::string> &&commandAliases_r ):
  ZypperBaseCommand (
    std::move( commandAliases_r ),
    // translators: command synopsis; do not translate lowercase words
    _("what-provides (wp) <CAPABILITY>"),
    // translators: command summary: what-provides, wp
    _("List packages providing specified capability."),
    // translators: command description what-provides
    str::Format("%1%\n\n%2%")
    % _("List all packages providing the specified capability.")
    // translators: command description what-provides: %1% is a zypper command line, %2% a command line option
    % ( str::Format(_("The command is an alias for '%1%' and performs a case-insensitive search. For a case-sensitive search call the search command and add the '%2%' option."))
        % "search --provides --match-exact"
        % "--case-sensitive" ),
    DisableAll
  )
{ }

int WhatProvidesCmd::execute( Zypper &zypper, const std::vector<std::string> &positionalArgs_r )
{
  // "what-provides" is obsolete
  // The "what-provides" now is included in "search" command, e.g.
  // zypper what-provides 'zypper>1.6'
  // zypper se --match-exact --provides 'zypper>1.6'
  zypper.out().info( str::Format(_("Command '%s' is replaced by '%s'.")) % "what-provides" % "search --provides --match-exact" );
  zypper.out().info( str::Format(_("See '%s' for all available options.")) % "help search" );

  SearchCmd cmd ( this->command() );
  cmd.addRequestedDependency( zypp::sat::SolvAttr::dep_provides );
  cmd.setMode( SearchCmd::MatchMode::Exact );
  cmd.setPositionalArguments( positionalArgs_r );

  return cmd.run( zypper );
}

