#include "framework.h"
#include "node.h"
#include "acme/filesystem/filesystem/directory_system.h"
#include "acme/filesystem/filesystem/file_system.h"
#include "acme/operating_system/cpu_features.h"
#include "acme/operating_system/summary.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>


//::user::enum_desktop _get_edesktop();
long long * freebsd_list_processes(int & c);
int get_executable_path(long long llPid, char *path, size_t path_len);
char ** list_loaded_modules(int & c, long long llPid);

namespace acme_freebsd
{


   node::node()
   {


   }


   node::~node()
   {


   }


   void node::initialize(::particle * pparticle)
   {

      // Ensure bundled libfontconfig.so uses the host FreeBSD fontconfig rules
      // rather than a build-time sysroot path that does not exist on user machines.
      if (!::getenv("FONTCONFIG_FILE") && !::getenv("FONTCONFIG_PATH"))
      {
         if (::access("/usr/local/etc/fonts/fonts.conf", R_OK) == 0)
         {
            ::setenv("FONTCONFIG_FILE", "/usr/local/etc/fonts/fonts.conf", 0);
            ::setenv("FONTCONFIG_PATH", "/usr/local/etc/fonts", 0);
         }
         else if (::access("/etc/fonts/fonts.conf", R_OK) == 0)
         {
            ::setenv("FONTCONFIG_FILE", "/etc/fonts/fonts.conf", 0);
            ::setenv("FONTCONFIG_PATH", "/etc/fonts", 0);
         }
      }

      //auto estatus =

      ::acme_darwin::node::initialize(pparticle);

//      if (!estatus)
//      {
//
//         return estatus;
//
//      }
//
//      return estatus;

   }

//   string node::get_user_name()
//   {
//
//      WCHAR wsz[1024];
//
//      DWORD dwSize = sizeof(wsz) / sizeof(WCHAR);
//
//      ::GetUserNameW(wsz, &dwSize);
//
//      return string(wsz);
//
//   }
//#include "aura/os/freebsd/_c.h"
//
//
//   bool node::_os_calc_app_dark_mode()
//   {
//
//      try
//      {
//
//         ::freebsd::registry::key key;
//
//         key.open(HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize");
//
//         unsigned int dw;
//
//         auto estatus = key._get("AppsUseLightTheme", dw);
//
//         if (::failed(estatus))
//         {
//
//            estatus = key._get("SystemUseLightTheme", dw);
//
//            if (::failed(estatus))
//            {
//
//               return false;            auto strUnameR = node()->get_posix_shell_command_output("uname -r");

            //printf_out("uname -r : %s\n\n", strUnameR.c_str());

//
//            }
//
//         }
//
//         return dw == 0;
//
//      }
//      catch (...)
//      {
//
//         return false;
//
//      }
//
//   }
//
//
//   bool node::_os_calc_system_dark_mode()
//   {
//
//      try
//      {
//
//         ::freebsd::registry::key key;
//
//         key.open(HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize");
//
//         unsigned int dw;
//
//         auto estatus = key._get("SystemUseLightTheme", dw);
//
//         if (::failed(estatus))
//         {
//
//            estatus = key._get("AppsUseLightTheme", dw);
//
//            if (::failed(estatus))
//            {
//
//               return false;
//
//            }
//
//         }
//
//         return dw == 0;
//
//      }
//      catch (...)
//      {
//
//         return false;
//
//      }
//
//   }
//
//
//   ::color::color node::get_default_color(::u64 u)
//   {
//
//      switch (u)
//      {
//      case COLOR_3DFACE:
//         return argb(127, 192, 192, 184);
//      case COLOR_WINDOW:
//         return argb(127, 255, 255, 255);
//      case COLOR_3DLIGHT:
//         return argb(127, 218, 218, 210);
//      case COLOR_3DHIGHLIGHT:
//         return argb(127, 238, 238, 230);
//      case COLOR_3DSHADOW:
//         return argb(127, 138, 138, 130);
//      case COLOR_3DDKSHADOW:
//         return argb(127, 90, 90, 80);
//      default:
//         break;
//      }
//
//      return argb(127, 0, 0, 0);
//
//   }
//
//   
//   void node::set_console_colors(unsigned int dwScreenColors, unsigned int dwPopupColors, unsigned int dwWindowAlpha)
//   {
//
//      ::freebsd::registry::key key(HKEY_CURRENT_USER, "Console", true);
//
//      key._set("ScreenColors", dwScreenColors);
//      key._set("PopupColors", dwPopupColors);
//      key._set("WindowAlpha", dwWindowAlpha);
//
//   }
//
//
//
//   ::e_status node::set_system_dark_mode1(bool bSet)
//   {
//
//      ::freebsd::registry::key key(HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", true);
//
//      unsigned int dwSystemUseLightTheme;
//      if (bSet)
//      {
//         dwSystemUseLightTheme = 0;
//      }
//      else
//      {
//         dwSystemUseLightTheme = 1;
//      }
//
//      key._set("SystemUsesLightTheme", dwSystemUseLightTheme);
//      return ::success;
//
//   }
//
//
//   ::e_status node::set_app_dark_mode1(bool bSet)
//   {
//
//      ::freebsd::registry::key key(HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", true);
//
//      unsigned int dwAppsUseLightTheme;
//      if (bSet)
//      {
//         dwAppsUseLightTheme = 0;
//      }
//      else
//      {
//         dwAppsUseLightTheme = 1;
//      }
//
//      key._set("AppsUseLightTheme", dwAppsUseLightTheme);
//
//      return ::success;
//
//   }
//
//   
//   double node::get_time_zone()
//   {
//
//      double dTimeZone = 0.;
//
//#ifdef FREEBSD
//      {
//         //time_t t = time(nullptr);
//
//         //struct tm *p = localtime(&t);
//
//         DYNAMIC_TIME_ZONE_INFORMATION i = {};
//
//         unsigned int dw = GetDynamicTimeZoneInformation(&i);
//
//         if (dw == TIME_ZONE_ID_STANDARD)
//         {
//
//            dTimeZone = -((double)(i.Bias + i.StandardBias) / 60.0);
//
//         }
//         else if (dw == TIME_ZONE_ID_DAYLIGHT)
//         {
//
//            dTimeZone = -((double)(i.Bias + i.DaylightBias) / 60.0);
//
//         }
//         else
//         {
//
//            dTimeZone = -((double)i.Bias / 60.0);
//
//         }
//
//      }
//#else
//      {
//
//         time_t t = time(nullptr);
//
//         struct tm lt = { 0 };
//
//         localtime_r(&t, &lt);
//
//         //printf("Offset to GMT is %lds.\n", lt.tm_gmtoff);
//
//         //printf("The time zone is '%s'.\n", lt.tm_zone);
//
//         dTimeZone = +((double)lt.tm_gmtoff / (60.0 * 60.0));
//
//      }
//#endif
//
//      return dTimeZone;
//
//   }
//
//
//   ::e_status node::open_folder(::file::path & pathFolder)
//   {
//
//      wstring wstrFolder(pathFolder);
//
//      int i = (int) (iptr) ::ShellExecuteW(nullptr, L"open", wstrFolder, nullptr, nullptr, SW_NORMAL);
//
//      if (i < 32)
//      {
//
//         switch (i)
//         {
//         case 0:
//            //The operating system is out of memory or resources.
//            return error_no_memory;
//         case ERROR_FILE_NOT_FOUND:
//            return error_file_not_found;
//            //The specified file was not found.
//         case ERROR_PATH_NOT_FOUND:
//            return error_path_not_found;
//            //            The specified path was not found.
//         case          ERROR_BAD_FORMAT:
//            return error_bad_format;
//            //The.exe file is invalid(non - Win32.exe or error in.exe image).
//            //case SE_ERR_ACCESSDENIED:
//            //         return error_access_denied;
//            ////The operating system denied access to the specified file.
//            //SE_ERR_ASSOCINCOMPLETE
//            //The file name association is incomplete or invalid.
//            //SE_ERR_DDEBUSY
//            //The DDE transaction could not be completed because other DDE transactions were being processed.
//            //SE_ERR_DDEFAIL
//            //The DDE transaction failed.
//            //SE_ERR_DDETIMEOUT
//            //The DDE transaction could not be completed because the request timed out.
//            //SE_ERR_DLLNOTFOUND
//            //The specified DLL was not found.
//            //SE_ERR_FNF
//            //The specified file was not found.
//            //SE_ERR_NOASSOC
//            //There is no application associated with the given file name extension.This error will also be returned if you attempt to print a file that is not printable.
//            //SE_ERR_OOM
//            //There was not enough memory to complete the operation.
//            //SE_ERR_PNF
//            //The specified path was not found.
//            //SE_ERR_SHARE
//            //A sharing violation occurred.*/
//         default:
//            return error_failed;
//         }
//
//      }
//
//      return ::success;
//
//   }
//
//
//   ::e_status node::register_dll(const ::file::path & pathDll)
//   {
//
//
//      string strPathDll;
//         
//      //#ifdef _DEBUG
//         
//      strPathDll = pathDll;
//         
//      //#else
//      //
//      //   strPathDll = m_psystem->m_pnodedir->matter() / "time" / process_platform_dir_name() /"stage/_desk_tb.dll";
//      //
//      //#endif
//         
//      string strParam;
//         
//      strParam = "/s \"" + strPathDll + "\"";
//         
//      //wstring wstrParam(strParam);
//         
//      //STARTUPINFOW si = {};
//         
//      //si.cb = sizeof(si);
//         
//      //si.wShowWindow = SW_HIDE;
//         
//      //PROCESS_INFORMATION pi = {};
//         
//      WCHAR wszSystem[2048];
//         
//      GetSystemDirectoryW(wszSystem, sizeof(wszSystem) / sizeof(WCHAR));
//         
//      wstring wstrSystem(wszSystem);
//         
//      ::file::path path(wstrSystem);
//         
//      path /= "regsvr32.exe";
//         
//      property_set set;
//         
//      set["privileged"] = true;
//         
//      if (!call_sync(path, strParam, path.folder(), ::e_display_none, 3_min, set))
//      {
//         
//         return false;
//         
//      }
//         
//      //if (CreateProcessW(wstrPath, wstrParam, nullptr, nullptr, false, 0, nullptr, wstrSystem, &si, &pi))
//      //{
//         
//      //   output_debug_string("created");
//         
//      //}
//      //else
//      //{
//         
//      //   output_debug_string("not created");
//         
//      //}
//         
//      //CloseHandle(pi.hProcess);
//         
//      //CloseHandle(pi.htask);
//         
//      return true;
//         
//   }
//
//
//   ::e_status node::start()
//   {
//
//      auto estatus = m_psystem->m_papexsystem->m_papex->thread_initialize(m_psystem->m_papexsystem);
//
//      if (!estatus)
//      {
//
//         return estatus;
//
//      }
//
//      estatus = m_psystem->on_start();
//
//      if (!estatus)
//      {
//
//         return estatus;
//
//      }
//
//      estatus = m_psystem->main();
//
//      if (!estatus)
//      {
//
//         return estatus;
//
//      }
//
//      estatus = m_psystem->inline_term();
//
//      if (!estatus)
//      {
//
//         return estatus;
//
//      }
//
//      return estatus;
//
//
//   }
//
//
//   ::e_status node::get_firefox_installation_info(string& strPathToExe, string& strInstallDirectory)
//   {
//
//#ifdef FREEBSD_DESKTOP
//
//      try
//      {
//
//         ::freebsd::registry::key key(HKEY_LOCAL_MACHINE, "SOFTWARE\\Mozilla\\Mozilla Firefox");
//
//         string strCurrentVersion;
//
//         key.get("CurrentVersion", strCurrentVersion);
//
//         key.open(HKEY_LOCAL_MACHINE, "SOFTWARE\\Mozilla\\Mozilla Firefox\\" + strCurrentVersion + "\\Main");
//
//         key.get("PathToExe", strPathToExe);
//
//         key.get("Install Directory", strInstallDirectory);
//
//      }
//      catch (const ::e_status& estatus)
//      {
//
//         return estatus;
//
//      }
//
//      return ::success;
//
//#else
//
//      return ::error_failed;
//
//#endif
//
//   }
//
//
//   ::e_status node::_001InitializeShellOpen()
//   {
//
//      //ASSERT(m_atomApp == nullptr && m_atomSystemTopic == nullptr); // do once
//
//      //m_atomApp            = ::GlobalAddAtomW(::str::international::utf8_to_unicode(m_strAppName));
//
//      //m_atomSystemTopic    = ::GlobalAddAtomW(L"system");
//
//      return ::success;
//
//   }
//
//
//   ::e_status node::process_init()
//   {
//
//      
//
//      defer_initialize_winsock();
//      return success;
//
//   }
//
//
//   string node::veriwell_multimedia_music_midi_get_default_library_name()
//   {
//
//      return "music_midi_mmsystem";
//
//   }
//
//
//   string node::multimedia_audio_mixer_get_default_library_name()
//   {
//
//      return "audio_mixer_mmsystem";
//
//   }
//
//
//   string node::multimedia_audio_get_default_library_name()
//   {
//
//      string str;
//
//      if (file_exists(m_psystem->m_pnodedir->system() / "config\\system\\audio.txt"))
//      {
//
//         str = file_as_string(m_psystem->m_pnodedir->system() / "config\\system\\audio.txt");
//
//      }
//      else
//      {
//
//         ::file::path strPath;
//
//         strPath = m_psystem->m_pnodedir->appdata() / "audio.txt";
//
//         str = file_as_string(strPath);
//
//      }
//
//      if (str.has_char())
//         return "audio_" + str;
//      else
//         return "audio_mmsystem";
//
//   }
//
//
   // Twitter Automator and Denis Lakic and UpWork contribution
// enzymes: Liveedu.tv, Twitch.tv and Mixer.com streamers and viewers
// Mummi and bilbo!!
// create call to :
   void node::install_crash_dump_reporting(const ::scoped_string & scopedstrModuleNameWithTheExeExtension)
   {

//      ::freebsd::registry::key k;
//
//      string strKey = "SOFTWARE\\Microsoft\\Windows\\Windows Error Reporting\\LocalDumps\\" + strModuleNameWithTheExeExtension;
//
//      if (k._open(HKEY_LOCAL_MACHINE, strKey, true))
//      {
//         ::file::path str = m_psystem->m_pnodedir->system() / "CrashDumps" / strModuleNameWithTheExeExtension;
//         wstring wstr = str;
//         RegSetValueExW(k.m_hkey, L"DumpFolder", 0, REG_EXPAND_SZ, (byte*)wstr.c_str(), unsigned int((wcslen(wstr) + 1) * sizeof(wchar_t)));
//         unsigned int dw = 10;
//         RegSetValueExW(k.m_hkey, L"DumpCount", 0, REG_DWORD, (byte*)&dw, sizeof(dw));
//         dw = 2;
//         RegSetValueExW(k.m_hkey, L"DumpType", 0, REG_DWORD, (byte*)&dw, sizeof(dw));
//
//      }
//
//      output_debug_string("test01");

   }
//
//
//   int g_iMemoryCountersStartable = 0;
//
//   bool node::memcnts()
//   {
//
//      if (g_iMemoryCountersStartable && g_iMemoryCounters < 0)
//      {
//
//         g_iMemoryCounters = file_exists(m_psystem->m_pnodedir->config() / "system/memory_counters.txt") ? 1 : 0;
//
//         if (g_iMemoryCounters)
//         {
//
//            g_pmutexMemoryCounters = new ::mutex(e_create_new, false, "Global\\ca2_memory_counters");
//
//         }
//
//      }
//
//      return g_iMemoryCountersStartable && g_iMemoryCounters;
//
//   }
//
//
//   ::file::path* g_pMemoryCounters = nullptr;
//
//
//   CLASS_DCL_ACME::file::path node::memcnts_base_path()
//   {
//
//      if (g_iMemoryCountersStartable && g_pMemoryCounters == nullptr)
//      {
//
//         g_pMemoryCounters = new ::file::path();
//
//#if defined(_UWP)
//
//         string strBasePath = m_psystem->m_pnodedir->system() / "memory_counters";
//
//#else
//
//         ::file::path strModule = module_path_from_pid(getpid());
//
//         string strBasePath = m_psystem->m_pnodedir->system() / "memory_counters" / strModule.title() / __str(getpid());
//
//#endif
//
//         * g_pMemoryCounters = strBasePath;
//
//      }
//
//      return *g_pMemoryCounters;
//
//   }
//
//


//   ::e_status node::datetime_to_filetime(::filetime_t * pfiletime, const ::datetime::time& time)
//   {
//
//      SYSTEMTIME sysTime;
//
//      sysTime.wYear = (::u16)time.GetYear();
//      sysTime.wMonth = (::u16)time.GetMonth();
//      sysTime.wDay = (::u16)time.GetDay();
//      sysTime.wHour = (::u16)time.GetHour();
//      sysTime.wMinute = (::u16)time.GetMinute();
//      sysTime.wSecond = (::u16)time.GetSecond();
//      sysTime.wMilliseconds = 0;
//
//      // convert system time to local file time
//      FILETIME localTime;
//
//      DWORD dwLastError = ::GetLastError();
//
//      if (!SystemTimeToFileTime((LPSYSTEMTIME)&sysTime, &localTime))
//      {
//
//         DWORD dwLastError = ::GetLastError();
//
//         return last_error_to_status(dwLastError);
//
//      }
//
//      // convert local file time to UTC file time
//      if (!LocalFileTimeToFileTime(&localTime, (FILETIME*)pfiletime))
//      {
//
//         DWORD dwLastError = ::GetLastError();
//
//         return last_error_to_status(dwLastError);
//
//      }
//
//      return ::success;
//
//   }


//   ::e_status node::last_error_to_status(DWORD dwLastError)
//   {
//
//      if (dwLastError == 0)
//      {
//
//         return ::success;
//
//      }
//      else
//      {
//
//         return error_failed;
//
//      }
//
//
//   }


   string node::audio_get_default_implementation_name()
   {

#ifdef FREEBSD_BASELINE_BUILD
      return "oss";
#else
      return "alsa";
#endif

   }


   string node::multimedia_audio_get_default_implementation_name()
   {

#ifdef FREEBSD_BASELINE_BUILD
      return system()->implementation_name("audio", "oss");
#else
      return ::acme_darwin::node::multimedia_audio_get_default_implementation_name();
#endif

   }


   void node::shell_open(const ::file::path & path, const ::scoped_string & scopedstrParams, const ::file::path & pathFolder)
   {

      string str(path);

      fork([this, str]()
           {

              auto launch_opener = [](const ::string & strExecutable, const ::string_array_base & straArgs) -> bool
              {
                 ::array_base < char * > argv;
                 argv.add(const_cast < char * >(strExecutable.c_str()));
                 for (auto & strArg : straArgs)
                 {
                    argv.add(const_cast < char * >(strArg.c_str()));
                 }
                 argv.add(nullptr);

                 pid_t pid = ::fork();
                 if (pid < 0)
                 {
                    return false;
                 }

                 if (pid == 0)
                 {
                    ::execv(strExecutable.c_str(), argv.data());
                    ::_exit(127);
                 }

                 int iStatus = 0;
                 pid_t pidWait = -1;
                 do
                 {
                    pidWait = waitpid(pid, &iStatus, 0);
                 } while (pidWait == -1 && errno == EINTR);

                 if (pidWait == pid)
                 {
                    return WIFEXITED(iStatus) && WEXITSTATUS(iStatus) == 0;
                 }

                 // Under SIGCHLD=SIG_IGN the kernel auto-reaps the child, so ECHILD means it ran.
                 return errno == ECHILD;
              };

              bool bGioFound = false;
              auto pathGio = command_find_path("gio");
              if (pathGio.has_character())
              {
                 bGioFound = true;
                 if (launch_opener(::string(pathGio), { "open", str }))
                 {
                    return;
                 }
                 warning() << "acme_freebsd::node::shell_open: 'gio open' failed for " << str;
              }

              bool bXdgOpenFound = false;
              auto pathXdgOpen = command_find_path("xdg-open");
              if (pathXdgOpen.has_character())
              {
                 bXdgOpenFound = true;
                 if (launch_opener(::string(pathXdgOpen), { str }))
                 {
                    return;
                 }
                 warning() << "acme_freebsd::node::shell_open: 'xdg-open' failed for " << str;
              }
              else if (!bGioFound)
              {
                 warning() << "acme_freebsd::node::shell_open: 'xdg-open' (xdg-utils) and 'gio' are not installed; trying fallback browsers for " << str;
              }

              if (str.case_insensitive_begins("http://") || str.case_insensitive_begins("https://"))
              {
                 string_array_base straBrowsers{ "firefox", "chromium", "chrome", "google-chrome", "brave", "epiphany", "falkon", "opera" };
                 if (posix_try_open_internet_link(str, {}, straBrowsers))
                 {
                    return;
                 }
              }

              if (!bXdgOpenFound)
              {
                 warning() << "Could not open '" << str << "': 'xdg-open' is not installed"
                           << (bGioFound ? " and 'gio open' failed" : " and 'gio' is not installed")
                           << ". Install 'xdg-utils' or configure a default browser.";
                 ::errf_line("Could not open '%s': 'xdg-open' is not installed%s.",
                             str.c_str(),
                             bGioFound ? " and 'gio open' failed" : " and 'gio' is not installed");
              }
              else
              {
                 warning() << "Could not open '" << str << "': no desktop opener or fallback browser succeeded.";
                 ::errf_line("Could not open '%s': no desktop opener or fallback browser succeeded.", str.c_str());
              }

           });

   }


   ::pointer <::operating_system::summary > node::operating_system_summary()
   {

      auto psummary = create_newø < ::operating_system::summary >();

      //::particle::initialize(pparticle);

      ::string strOs;

      ::string strVer;

      //}

      // freedesktop.org and systemd

      if (file_system()->exists("/etc/os-release"))
      {

         auto str = file_system()->as_string("/etc/os-release");

         ::property_set set;

         set.parse_standard_configuration(str);

         //string strNetworkPayload =set.get_network_payload();

         psummary->m_strSystem = set["ID"];
         psummary->m_strSystemBranch = set["VARIANT_ID"];
         psummary->m_strAmbient = psummary->m_strSystemBranch;
         psummary->m_strSystemRelease = set["VERSION_ID"];
         psummary->m_strSystemFamily = set["ID_LIKE"];

         character_count iDot = psummary->m_strSystemRelease.find_index('.');

         if(iDot > 0)
         {

            psummary->m_strSystemRelease = psummary->m_strSystemRelease.left(iDot);

         }

         psummary->m_strSystem.make_lower();
         psummary->m_strSystemBranch.make_lower();
         psummary->m_strAmbient.make_lower();
         psummary->m_strSystemRelease.make_lower();
         psummary->m_strSystemFamily.make_lower();

      }
      else
      {
  
			auto strUnameR = get_posix_shell_command_output("uname -r");

			printf_out("uname -r : %s\n\n", strUnameR.c_str());
			
			::string strSystemRelease = strUnameR.get_word("-");

			printf_out("System Release : %s\n\n", strSystemRelease.c_str());
			
		   psummary->m_strSystemRelease = strSystemRelease;

         psummary->m_strSystemRelease.make_lower();

      }

      auto strArchitecture = ::operating_system::machine_architecture();

      auto strLowerCaseCurrentDesktop = this->get_environment_variable("XDG_CURRENT_DESKTOP").lowered();

      //# echo "lower case xdg_current_desktop is $__SYSTEM_LOWER_CASE_CURRENT_DESKTOP"
      if (strLowerCaseCurrentDesktop.contains("gnome"))
      {
         //      if contains
         //      $__SYSTEM_LOWER_CASE_CURRENT_DESKTOP
         //      "gnome";
         //      then
         //
         //# echo "lower case xdg_current_desktop contains gnome"

         psummary->m_strAmbient = "gnome";

      }
      else if (strLowerCaseCurrentDesktop.contains("kde"))
      {
         //      elif
         //      contains
         //      $__SYSTEM_LOWER_CASE_CURRENT_DESKTOP
         //      "kde";
         //      then
         //
         //# echo "lower case xdg_current_desktop contains gnome"

         psummary->m_strAmbient = "kde";

      }
      else if (strLowerCaseCurrentDesktop.contains("lxde"))
      {
         //      elif
         //      contains
         //      $__SYSTEM_LOWER_CASE_CURRENT_DESKTOP
         //      "lxde";
         //      then
         //
         //# echo "lower case xdg_current_desktop contains lxde"

         psummary->m_strAmbient = "lxde";

      }
      else if (strLowerCaseCurrentDesktop.contains("xfce"))
      {

         psummary->m_strAmbient = "xfce";

      }

      if(psummary->m_strSystemBranch.is_empty())
      {

         psummary->m_strSystemBranch = psummary->m_strAmbient;

      }

      psummary->m_strSystemArchitecture = strArchitecture;

      psummary->m_strSystemAmbientReleaseArchitecture=psummary->m_strSystem + "/" + psummary->m_strSystemBranch + "/" + psummary->m_strSystemRelease / psummary->m_strSystemArchitecture;

      auto pathHomeBinary = directory_system()->home() / "bin";

      auto pathToolBinary = directory_system()->home() / "code/operating_system/tool/bin";

      auto pathToolBinaryArchitecture = pathToolBinary / strArchitecture;

      psummary->m_strPathPrefix = ::string(pathHomeBinary) + ":" + ::string(pathToolBinary) + ":" + ::string(pathToolBinaryArchitecture);

      //psummary->m_strUnderscoreOperatingSystem = psummary->m_strSlashedStore;

      //psummary->m_strSlashedIntegration = psummary->m_strSlashedStore;

      //psummary->m_strUnderscoreOperatingSystem.find_replace("/", "_");

      // this->set_environment_variable("__SYSTEM", psummary->m_strSystem);
      // this->set_environment_variable("__SYSTEM_FAMILY", psummary->m_strSystemFamily);
      // this->set_environment_variable("__SYSTEM_BRANCH", psummary->m_strSystemBranch);
      // this->set_environment_variable("__SYSTEM_RELEASE", psummary->m_strSystemRelease);
      // this->set_environment_variable("__SYSTEM_AMBIENT_RELEASE", psummary->m_strSystemAmbientRelease);
      // //this->set_environment_variable("__SYSTEM_SLASHED_INTEGRATION", psummary->m_strSlashedIntegration);
      // //this->set_environment_variable("__SYSTEM_UNDERSCORE_OPERATING_SYSTEM", psummary->m_strUnderscoreOperatingSystem);
      // this->set_environment_variable("__SYSTEM_SUDO_INSTALL", psummary->m_strSudoInstall);
      // this->set_environment_variable("__AMBIENT", psummary->m_strAmbient);
      // this->set_environment_variable("__SYSTEM_TERMINAL", psummary->m_strTerminal);

      return psummary;

   }


   ::string node::default_component_implementation(const ::scoped_string & scopedstrComponentName)
   {

#if defined(CUBE)

      return "command_line";

#else

      if(scopedstrComponentName == "nano_archive")
      {

         return "libarchive";

      }
      else if(scopedstrComponentName == "nano_http")
      {

#ifdef FREEBSD

         return "libcurl";

#elif defined(WINDOWS_DESKTOP)

         return "wininet";

#endif

      }
      else if(scopedstrComponentName == "nano_idn")
      {

         return "libidn";

      }

#endif

      return ::acme_darwin::node::default_component_implementation(scopedstrComponentName);

   }


   ::process_identifier_array node::processes_identifiers() {
       ::process_identifier_array processidentifierarray;

       int count = 0;

       auto pll = freebsd_list_processes(count);

       if(pll) {
           processidentifierarray.set_size(count);

           for(int i = 0; i < count; i++)
           {

               processidentifierarray[i] = pll[i];
           }
            free(pll);
       }

       return ::transfer(processidentifierarray);
   }

   ::file::path_array_base node::process_identifier_modules_paths(process_identifier processidentifier) {

       int c = 0;
       auto pp= list_loaded_modules(c, processidentifier);
       ::file::path_array patha;
       if(pp)
       {

           patha.set_size(c);
           for(int i = 0; i < c; i++)
           {

               auto p=pp[i];

               patha[i] = p;

           }
           free(pp);

       }
return ::transfer(patha);
   }


   namespace
   {
      ::string run_command_line(const char * pszCmd)
      {
         FILE * fp = ::popen(pszCmd, "r");
         if (!fp) return {};
         ::string out;
         char buf[512];
         while (::fgets(buf, sizeof(buf), fp))
         {
            out += buf;
         }
         ::pclose(fp);
         return out;
      }

      bool is_monospace_family(const ::string & strFamily)
      {
         ::string lower = strFamily;
         lower.make_lower();
         return lower.contains("mono")
            || lower.contains("courier")
            || lower.contains("fixed")
            || lower.contains("typewriter")
            || lower.contains("console")
            || lower.contains("terminal");
      }

      ::string strip_pango_font_size(const ::string & strSpec)
      {
         ::string s = strSpec;
         s.trim();
         s.begins_eat("'");
         s.ends_eat("'");
         s.begins_eat("\"");
         s.ends_eat("\"");
         s.trim();
         // Strip trailing numeric size token (e.g. "Cantarell 11" -> "Cantarell")
         auto lastSpace = s.rear_find_index(' ');
         if (lastSpace > 0)
         {
            ::string tail = s.substr(lastSpace + 1);
            bool bNumeric = tail.has_character();
            for (auto ch : tail)
            {
               if (!((ch >= '0' && ch <= '9') || ch == '.'))
               {
                  bNumeric = false;
                  break;
               }
            }
            if (bNumeric)
            {
               s = s.left(lastSpace).trimmed();
            }
         }
         // Strip trailing style keywords if present
         static const char * const kStyles[] = {
            " Regular", " Medium", " Bold", " Light", " SemiBold", " Semi-Bold",
            " Book", " Normal", " Italic", " Oblique"
         };
         for (auto pszStyle : kStyles)
         {
            s.case_insensitive_ends_eat(pszStyle);
         }
         s.trim();
         return s;
      }

      ::string read_kde_ui_font()
      {
         const char * pszHome = ::getenv("HOME");
         if (!pszHome || !*pszHome) return {};
         ::string strPath = ::string(pszHome) + "/.config/kdeglobals";
         FILE * fp = ::fopen(strPath.c_str(), "r");
         if (!fp) return {};
         char line[1024];
         bool inGeneral = false;
         ::string strFont;
         while (::fgets(line, sizeof(line), fp))
         {
            ::string s(line);
            s.trim();
            if (s.begins("["))
            {
               inGeneral = s.case_insensitive_equals("[General]");
               continue;
            }
            if (inGeneral && s.begins_eat("font="))
            {
               auto comma = s.find_index(',');
               if (comma > 0) s = s.left(comma);
               s.trim();
               strFont = s;
               break;
            }
         }
         ::fclose(fp);
         return strFont;
      }

      ::string read_gnome_ui_font()
      {
         ::string out = run_command_line("gsettings get org.gnome.desktop.interface font-name 2>/dev/null");
         auto nl = out.find_index('\n');
         if (nl >= 0) out = out.left(nl);
         return strip_pango_font_size(out);
      }

      ::string_array_base list_installed_font_families()
      {
         ::string_array_base families;
         ::string out = run_command_line("fc-list : family 2>/dev/null");
         character_count pos = 0;
         character_count len = out.length();
         while (pos < len)
         {
            character_count nl = out.find_index('\n', pos);
            if (nl < 0) nl = len;
            ::string line = out.substr(pos, nl - pos);
            pos = nl + 1;
            // fc-list can output comma-separated aliases per line
            character_count cpos = 0;
            while (cpos < line.length())
            {
               character_count comma = line.find_index(',', cpos);
               if (comma < 0) comma = line.length();
               ::string fam = line.substr(cpos, comma - cpos).trimmed();
               cpos = comma + 1;
               if (fam.has_character())
               {
                  families.add(fam);
               }
            }
         }
         return families;
      }

      bool has_installed_family(const ::string_array_base & families, const ::string & strCandidate)
      {
         if (strCandidate.is_empty()) return false;
         for (auto & fam : families)
         {
            if (fam.case_insensitive_equals(strCandidate))
            {
               return true;
            }
         }
         return false;
      }
   } // anonymous namespace


   ::string node::font_name(enum_font efont)
   {
      if (efont == e_font_sans_ui)
      {
         if (m_strSansUiFont.has_character())
         {
            return m_strSansUiFont;
         }

         auto installed = list_installed_font_families();
         const bool bHasInstalledList = installed.has_element();

         auto acceptCandidate = [&](const ::string & strCandidate) -> bool
         {
            if (strCandidate.is_empty() || is_monospace_family(strCandidate))
            {
               return false;
            }
            if (bHasInstalledList && !has_installed_family(installed, strCandidate))
            {
               return false;
            }
            m_strSansUiFont = strCandidate;
            return true;
         };

         // 1. Check current Freedesktop desktop environment UI font preference
         const char * pszDesktop = ::getenv("XDG_CURRENT_DESKTOP");
         ::string strDesktop = pszDesktop ? ::string(pszDesktop) : ::string();
         strDesktop.make_lower();

         if (strDesktop.contains("kde") || strDesktop.contains("plasma"))
         {
            if (acceptCandidate(read_kde_ui_font())) return m_strSansUiFont;
         }
         else if (strDesktop.contains("gnome") || strDesktop.contains("gtk")
            || strDesktop.contains("mate") || strDesktop.contains("cinnamon")
            || strDesktop.contains("xfce"))
         {
            if (acceptCandidate(read_gnome_ui_font())) return m_strSansUiFont;
         }
         else
         {
            if (acceptCandidate(read_gnome_ui_font())) return m_strSansUiFont;
            if (acceptCandidate(read_kde_ui_font())) return m_strSansUiFont;
         }

         // 2. Ranked eligibility list of clean proportional sans-serif UI fonts on FreeBSD
         static const char * const kRankedSansUiFonts[] = {
            "Adwaita Sans",
            "Cantarell",
            "Noto Sans",
            "Inter",
            "Ubuntu",
            "Liberation Sans",
            "DejaVu Sans",
            "FreeSans",
            "Droid Sans",
            "Bitstream Vera Sans",
            "Clear Sans",
            "Roboto",
            "Open Sans"
         };

         if (bHasInstalledList)
         {
            for (auto pszFont : kRankedSansUiFonts)
            {
               if (acceptCandidate(pszFont))
               {
                  return m_strSansUiFont;
               }
            }
         }

         // 3. Fall back to fontconfig's resolved sans-serif if it is proportional
         ::string fcSans = run_command_line("fc-match -f '%{family}\n' sans-serif 2>/dev/null");
         auto nl = fcSans.find_index('\n');
         if (nl >= 0) fcSans = fcSans.left(nl);
         auto comma = fcSans.find_index(',');
         if (comma > 0) fcSans = fcSans.left(comma);
         fcSans.trim();
         if (fcSans.has_character() && !is_monospace_family(fcSans))
         {
            m_strSansUiFont = fcSans;
            return m_strSansUiFont;
         }

         m_strSansUiFont = ::acme_darwin::node::font_name(efont);
         return m_strSansUiFont;
      }

      return ::acme_darwin::node::font_name(efont);
   }


} // namespace acme_freebsd



