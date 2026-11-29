/*
** Nofrendo (c) 1998-2000 Matthew Conte (matt@conte.com)
**
**
** This program is free software; you can redistribute it and/or
** modify it under the terms of version 2 of the GNU Library General
** Public License as published by the Free Software Foundation.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
** Library General Public License for more details.  To obtain a
** copy of the GNU Library General Public License, write to the Free
** Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
**
** Any permitted reproduction of these routines, in whole or in part,
** must bear this legend.
**
**
** map206.c
**
** Mapper #206 (Namco 108/109/118 / Tengen MIMIC-1 / DxROM)
*/

#include "../noftypes.h"
#include "../nes/nes_mmc.h"

static uint8 command;

static void map206_init(void)
{
   command = 0;

   mmc_bankrom(8, 0x8000, 0);
   mmc_bankrom(8, 0xA000, 1);
   mmc_bankrom(8, 0xC000, (mmc_getinfo()->rom_banks * 2) - 2);
   mmc_bankrom(8, 0xE000, MMC_LASTBANK);
}

static void map206_write(uint32 address, uint8 value)
{
   switch (address & 0xE001)
   {
   case 0x8000:
      command = value & 0x07;
      break;

   case 0x8001:
      switch (command)
      {
      case 0:
         value &= 0x3E;
         mmc_bankvrom(1, 0x0000, value);
         mmc_bankvrom(1, 0x0400, value + 1);
         break;

      case 1:
         value &= 0x3E;
         mmc_bankvrom(1, 0x0800, value);
         mmc_bankvrom(1, 0x0C00, value + 1);
         break;

      case 2:
         mmc_bankvrom(1, 0x1000, value & 0x3F);
         break;

      case 3:
         mmc_bankvrom(1, 0x1400, value & 0x3F);
         break;

      case 4:
         mmc_bankvrom(1, 0x1800, value & 0x3F);
         break;

      case 5:
         mmc_bankvrom(1, 0x1C00, value & 0x3F);
         break;

      case 6:
         mmc_bankrom(8, 0x8000, value & 0x0F);
         break;

      case 7:
         mmc_bankrom(8, 0xA000, value & 0x0F);
         break;
      }
      break;
   }
}

static map_memwrite map206_memwrite[] =
    {
        {0x8000, 0x9FFF, map206_write},
        {-1, -1, NULL}};

mapintf_t map206_intf =
    {
        206,                 /* Mapper number */
        "Namco 118 / DxROM", /* Mapper name */
        map206_init,         /* Initialization routine */
        NULL,                /* VBlank callback */
        NULL,                /* HBlank callback */
        NULL,                /* Get state (SNSS) */
        NULL,                /* Set state (SNSS) */
        NULL,                /* Memory read structure */
        map206_memwrite,     /* Memory write structure */
        NULL                 /* External sound device */
};
