# jul/17/2026 00:37:15 by RouterOS 6.49.18
# software id = 6WPZ-4YT2
#
# model = RB941-2nD
# serial number = D1190CBC7705
/interface wireless security-profiles
set [ find default=yes ] supplicant-identity=MikroTik
add authentication-types=wpa-psk,wpa2-psk,wpa-eap,wpa2-eap mode=dynamic-keys \
    name=REDMI supplicant-identity="" wpa-pre-shared-key=4sahabat \
    wpa2-pre-shared-key=4sahabat
/interface wireless
set [ find default-name=wlan1 ] disabled=no security-profile=REDMI ssid=REDMI
add comment="hotspot akses user" disabled=no mac-address=4A:8F:5A:6E:B2:8B \
    master-interface=wlan1 name=wlan2 ssid=WifiCoin wps-mode=disabled
/interface wireless manual-tx-power-table
set wlan2 comment="hotspot akses user"
/interface wireless nstreme
set *E comment="hotspot akses user"
/ip hotspot profile
add hotspot-address=10.5.50.1 name=hsprof1
/ip pool
add name=hs-pool-14 ranges=10.5.50.100-10.5.50.254
/ip dhcp-server
add address-pool=hs-pool-14 disabled=no interface=wlan2 lease-time=1h name=\
    dhcp1
/ip hotspot
add address-pool=hs-pool-14 disabled=no interface=wlan2 name=hotspot1 \
    profile=hsprof1
/ip neighbor discovery-settings
set discover-interface-list=!dynamic
/ip address
add address=192.168.1.2 interface=ether1 network=192.168.1.1
add address=10.5.50.1/24 comment="hotspot network" interface=wlan2 network=\
    10.5.50.0
/ip dhcp-client
add comment=dhcpclientredmi disabled=no interface=wlan1
/ip dhcp-server network
add address=10.5.50.0/24 comment="hotspot network" gateway=10.5.50.1
/ip dns
set servers=8.8.8.8
/ip firewall filter
add action=passthrough chain=unused-hs-chain comment=\
    "place hotspot rules here" disabled=yes
/ip firewall nat
add action=passthrough chain=unused-hs-chain comment=\
    "place hotspot rules here" disabled=yes
add action=masquerade chain=srcnat comment="masquerade hotspot network" \
    src-address=10.5.50.0/24
add action=masquerade chain=srcnat disabled=yes out-interface=wlan1
/ip hotspot user
add name=admin password=4sahabat
add comment=usertest name=maidi password=4sahabat server=hotspot1
/system clock
set time-zone-autodetect=no time-zone-name=Asia/Jakarta
/system identity
set name=WifiCoin
